/**
  HAND WRITTEN - not generated. Not in the original: only for builds with OPENSHC_PERFORMANCE.

  path: 'OpenSHC/Map/Navigation/PathFindingState/HopelessSearches.hpp'

  Recognises searches of doPathfinding that must fail, so that they can be skipped. The failed search
  visits every tile it can reach, which makes it the most expensive kind. Skipping it gives the same
  answer; the only difference is that no tile is marked as visited, and nothing reads the marks of a
  failed search of doPathfinding.

  include in: doPathfinding.cpp
*/

#pragma once

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {
        namespace HopelessSearches {

            // the tiles looked at around a goal before the real search is started after all
            static int const SURROUNDINGS_LIMIT = 1000;
            static int const MAX_AREAS = 32;
            static int const TILE_COUNT = sizeof(DAT_TileMapState.PathLinkageLayer);

            // One area a unit could not leave: a bit per tile. The searched area is closed, so whoever stands in it
            // cannot reach anything outside, as long as the links between the tiles stay as they are.
            struct ClosedAreas {
                uchar linkage[TILE_COUNT]; // PathLinkageLayer when the areas were stored
                uchar tiles[MAX_AREAS][(TILE_COUNT + 7) / 8];
                int count;
                int next;
            };
            static ClosedAreas closedAreas;

            static bool isTileIn(uchar const* area, int tile) { return ((area[tile >> 3] >> (tile & 7)) & 1) != 0; }

            // Comparing the whole layer costs a few microseconds. That is why it is only done when an area fits.
            static bool isLinkageUnchanged()
            {
                int const* const stored = (int const*)closedAreas.linkage;
                int const* const current = (int const*)DAT_TileMapState.PathLinkageLayer;
                for (int i = 0; i < TILE_COUNT / 4; i += 4) {
                    if (((stored[i] ^ current[i]) | (stored[i + 1] ^ current[i + 1]) | (stored[i + 2] ^ current[i + 2])
                            | (stored[i + 3] ^ current[i + 3]))
                        != 0) {
                        return false;
                    }
                }
                return true;
            }

            // True when an earlier search has shown that goalTile cannot be reached from startTile.
            static bool isKnownUnreachable(int startTile, int goalTile)
            {
                for (int i = 0; i < closedAreas.count; i++) {
                    if (isTileIn(closedAreas.tiles[i], startTile) && !isTileIn(closedAreas.tiles[i], goalTile)) {
                        if (isLinkageUnchanged()) {
                            return true;
                        }
                        closedAreas.count = 0;
                        closedAreas.next = 0;
                        return false;
                    }
                }
                return false;
            }

            // Call after findLinkageBasedPathOrWalkRadius failed. Keeps the searched area if the search ran out of
            // tiles; one that hit a limit proves nothing.
            static void rememberFailedSearch(PathFindingStatePartB const& queue)
            {
                if (queue.readIndex != queue.writeIndex) {
                    return;
                }
                if (closedAreas.count == 0 || !isLinkageUnchanged()) {
                    closedAreas.count = 0;
                    closedAreas.next = 0;
                    memcpy(closedAreas.linkage, DAT_TileMapState.PathLinkageLayer, TILE_COUNT);
                }
                uchar* const area = closedAreas.tiles[closedAreas.next];
                memset(area, 0, sizeof(closedAreas.tiles[0]));
                for (int i = 0; i < queue.writeIndex; i++) {
                    int const tile = queue.tilesQueue[i];
                    area[tile >> 3] |= 1 << (tile & 7);
                }
                closedAreas.next = (closedAreas.next + 1) % MAX_AREAS;
                if (closedAreas.count < MAX_AREAS) {
                    closedAreas.count++;
                }
            }

            // True when findLinkageBasedPathThroughFreeTiles cannot reach the goal, because a unit stands on it or
            // other units and walls enclose it. Walks backwards from the goal over free tiles.
            static bool isGoalEnclosed(int startTile, int goalTile, int goalY)
            {
                if (startTile == goalTile) {
                    return false;
                }
                if (DAT_TileMapState.OccupancyLayer[goalTile] != 0) {
                    return true;
                }
                // the direction order of directionTranslationMatrix: north, then clockwise
                static int const yOffsets[Enums::PFC_DIRECTIONS] = { -1, -1, 0, 1, 1, 1, 0, -1 };
                static uint visited[TILE_COUNT];
                static uint visit = 0;
                int tiles[SURROUNDINGS_LIMIT + Enums::PFC_DIRECTIONS];
                int rows[SURROUNDINGS_LIMIT + Enums::PFC_DIRECTIONS];
                visit++;
                visited[goalTile] = visit;
                tiles[0] = goalTile;
                rows[0] = goalY;
                int count = 1;
                for (int i = 0; i < count; i++) {
                    if (count > SURROUNDINGS_LIMIT) {
                        return false;
                    }
                    for (int direction = 0; direction < Enums::PFC_DIRECTIONS; direction++) {
                        int const tile = tiles[i] + DAT_TileMapState.directionTranslationMatrix[rows[i]][direction];
                        // the link leads from that tile to this one, so it is the opposite direction
                        int const link = 1 << ((direction + 4) % Enums::PFC_DIRECTIONS);
                        if (visited[tile] == visit || (DAT_TileMapState.PathLinkageLayer[tile] & link) == 0) {
                            continue;
                        }
                        if (tile == startTile) {
                            return false;
                        }
                        if (DAT_TileMapState.OccupancyLayer[tile] == 0) {
                            visited[tile] = visit;
                            tiles[count] = tile;
                            rows[count] = rows[i] + yOffsets[direction];
                            count++;
                        }
                    }
                }
                return true;
            }

            // Leaves the search number and the visited marks as after a search that found nothing.
            static void skipSearch(PathFindingState& state)
            {
                state.searchGeneration++;
                if (state.searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                    state.searchGeneration = 1;
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
                }
            }

        }
    }
}
}
