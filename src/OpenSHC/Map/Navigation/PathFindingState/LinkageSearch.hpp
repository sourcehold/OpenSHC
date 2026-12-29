/**
  HAND WRITTEN - not generated. Not in the original: only for builds with OPENSHC_PERFORMANCE.

  path: 'OpenSHC/Map/Navigation/PathFindingState/LinkageSearch.hpp'

  The breadth-first search of findLinkageBasedPathOrWalkRadius and findLinkageBasedPathThroughFreeTiles
  without the assembly of LinkageNeighbourAsm.hpp. It visits the same tiles in the same order and leaves the
  same queue, distances and marks behind, so a search can also be continued by the original code.

  Visited tiles are also kept as one bit per tile. That way the eight neighbours of a tile are tested with a
  few bit operations instead of eight reads of the WalkLayer.

  include in: findLinkageBasedPathOrWalkRadius.cpp, findLinkageBasedPathThroughFreeTiles.cpp
*/

#pragma once

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <intrin.h>
#pragma intrinsic(_BitScanForward)

namespace OpenSHC {
namespace Map {
    namespace Navigation {
        namespace LinkageSearch {

            // The order in which the original enters the neighbours: W, E, N, NW, NE, S, SW, SE. Bit n of the
            // neighbour masks below is the n-th of them.
            static int const NEIGHBOURS = 8;
            static uchar const linkOfNeighbour[NEIGHBOURS] = { 0x40, 0x04, 0x01, 0x80, 0x02, 0x10, 0x20, 0x08 };
            static int const xOffsets[NEIGHBOURS] = { -1, 1, 0, -1, 1, 0, -1, 1 };
            static int const yOffsets[NEIGHBOURS] = { 0, 0, -1, -1, -1, 1, 1, 1 };
            static int const stepCosts[NEIGHBOURS] = { 1, 1, 1, 2, 2, 1, 2, 2 };

            // One bit per tile, with a border of one row above and below and eight tiles left and right.
            static int const BORDER = 8;
            static uchar visited[MC_MAP_XY_LIMIT + 2][(MC_MAP_XY_LIMIT + 2 * BORDER) / 8 + 1];
            // the rows the previous search wrote to
            static int firstUsedRow = 0;
            static int lastUsedRow = MC_MAP_XY_LIMIT + 1;

            static uchar neighboursOfLinkage[256];
            // for three visited bits (west, middle, east) of a row: the neighbours they stand for
            static uchar neighboursAbove[8];
            static uchar neighboursBeside[8];
            static uchar neighboursBelow[8];

            static void prepareTables()
            {
                if (neighboursAbove[7] != 0) {
                    return;
                }
                for (int linkage = 0; linkage < 256; linkage++) {
                    for (int n = 0; n < NEIGHBOURS; n++) {
                        if ((linkage & linkOfNeighbour[n]) != 0) {
                            neighboursOfLinkage[linkage] |= 1 << n;
                        }
                    }
                }
                for (int bits = 0; bits < 8; bits++) {
                    for (int n = 0; n < NEIGHBOURS; n++) {
                        if ((bits & (1 << (xOffsets[n] + 1))) != 0) {
                            uchar* const table = yOffsets[n] < 0 ? neighboursAbove
                                : yOffsets[n] == 0               ? neighboursBeside
                                                                 : neighboursBelow;
                            table[bits] |= 1 << n;
                        }
                    }
                }
            }

            static __forceinline void setVisited(int x, int y)
            {
                visited[y + 1][(x + BORDER) >> 3] |= 1 << ((x + BORDER) & 7);
            }

            // the visited bits of x - 1, x and x + 1
            static __forceinline int getVisitedAround(uchar const* row, int x)
            {
                int const first = x + BORDER - 1;
                return (*(ushort const*)(row + (first >> 3)) >> (first & 7)) & 7;
            }

            // Searches from (x, y), which must be on the map, with the tile (x, y) already in the queue and marked.
            // FREE_TILES_ONLY: tiles with a unit are not entered. Otherwise the search ends at distanceLimit.
            template <bool FREE_TILES_ONLY>
            static BOOLEnum run(
                PathFindingState& state, int x, int y, int targetTile, int maxIterations, int distanceLimit)
            {
                prepareTables();
                memset(visited[firstUsedRow], 0, (lastUsedRow - firstUsedRow + 1) * sizeof(visited[0]));
                setVisited(x, y);
                int firstRow = y;
                int lastRow = y;

                int* const tilesQueue = state.searchQueue.tilesQueue;
                short* const yQueue = state.searchQueue.yQueue;
                short const generation = (short)state.searchGeneration;
                int writeIndex = 1;
                int readIndex = 0;
                int depth = 0;
                BOOLEnum found = FALSE;
                while (readIndex != writeIndex && depth < maxIterations) {
                    depth++;
                    int const tile = tilesQueue[readIndex];
                    if (tile == targetTile) {
                        found = TRUE;
                        break;
                    }
                    int const distance = DAT_TileMapState.CertainPathLayer[tile];
                    if (!FREE_TILES_ONLY && distance + 1 >= distanceLimit) {
                        break;
                    }
                    int const tileY = yQueue[readIndex];
                    int const tileX = tile - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
                    unsigned long open = neighboursOfLinkage[DAT_TileMapState.PathLinkageLayer[tile]]
                        & ~(neighboursAbove[getVisitedAround(visited[tileY], tileX)]
                            | neighboursBeside[getVisitedAround(visited[tileY + 1], tileX)]
                            | neighboursBelow[getVisitedAround(visited[tileY + 2], tileX)]);
                    if (open != 0) {
                        if (tileY - 1 < firstRow) {
                            firstRow = tileY - 1;
                        }
                        if (tileY + 1 > lastRow) {
                            lastRow = tileY + 1;
                        }
                        int const rowOffsets[3] = { DAT_TileMapState.directionTranslationMatrix[tileY][MC_MAP_NORTH], 0,
                            DAT_TileMapState.directionTranslationMatrix[tileY][MC_MAP_SOUTH] };
                        do {
                            unsigned long n;
                            _BitScanForward(&n, open);
                            open &= open - 1;
                            int const neighbour = tile + rowOffsets[yOffsets[n] + 1] + xOffsets[n];
                            int const neighbourY = tileY + yOffsets[n];
                            // the bit is also set for an occupied tile, which only saves looking at it again
                            setVisited(tileX + xOffsets[n], neighbourY);
                            if (FREE_TILES_ONLY && DAT_TileMapState.OccupancyLayer[neighbour] != 0) {
                                continue;
                            }
                            DAT_TileMapState.CertainPathLayer[neighbour] = (short)(distance + stepCosts[n]);
                            DAT_TileMapState.WalkLayer[neighbour] = generation;
                            tilesQueue[writeIndex] = neighbour;
                            yQueue[writeIndex] = (short)neighbourY;
                            writeIndex++;
                        } while (open != 0);
                    }
                    readIndex++;
                }
                firstUsedRow = firstRow + 1;
                lastUsedRow = lastRow + 1;
                state.searchQueue.writeIndex = writeIndex;
                state.searchQueue.readIndex = readIndex;
                state.searchQueue.depth = depth;
                return found;
            }

        }
    }
}
}
