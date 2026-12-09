#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8IntXY.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8IntXY;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049DDC0
        void PathFindingState::budgetFloodFillOnCertainPathLayer(uint x, uint y, int marker, int budget)
        {
            int readIndex = 0;
            int writeIndex = 1;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return;
            }
            this->DAT_Mini_spreads++;
            struct {
                uint ys[1000];
                uint xs[1000];
                uint tiles[1000];
            } queue;
            queue.ys[0] = y;
            queue.xs[0] = x;
            queue.tiles[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            do {
                uint const tile = queue.tiles[readIndex];
                if (tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return;
                }
                if (writeIndex >= budget) {
                    return;
                }
                if (writeIndex >= 999) {
                    return;
                }
                // Structurally closer (structural_diff kind 0.984 / delta 0 against 0.935 / 0 here) but lower in
                // raw match (quick_diff 0.761 against 0.913 here): read y before x below, and in the enqueue arm
                // store queue.tiles first, then queue.xs, then queue.ys:
                //
                //   y = queue.ys[readIndex];
                //   x = queue.xs[readIndex];
                //   ...
                //   queue.tiles[writeIndex] = candidate;
                //   queue.xs[writeIndex] = ... + x;
                //   queue.ys[writeIndex] = ... + y;
                //
                // That keeps the original's instruction order (all three queue stores before `add eax, 1`), but
                // the allocation differs: readIndex goes to edx instead of ecx, the tile to ecx instead of
                // ebp and the direction-row pointer to esi instead of ecx. With x read first and queue.xs stored
                // first the registers match, and what remains is the scheduler moving writeIndex++ above the
                // queue.tiles and queue.xs stores, which it then addresses with displacements rebased by -4.
                x = queue.xs[readIndex];
                y = queue.ys[readIndex];
                DAT_TileMapState::instance.CertainPathLayer[tile] = (short)marker;
                for (int direction = 0; direction < CD_UPPER_LIMIT; direction++) {
                    uint const candidate = DAT_TileMapState::instance.directionTranslationMatrix[y][direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[candidate] != this->searchGeneration) {
                        budget--;
                        continue;
                    }
                    short const certainPath = DAT_TileMapState::instance.CertainPathLayer[candidate];
                    if (certainPath == marker) {
                        budget--;
                    } else if (certainPath > 0) {
                        DAT_TileMapState::instance.CertainPathLayer[candidate] = (short)marker;
                        queue.xs[writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .int_.xOffset
                            + x;
                        queue.tiles[writeIndex] = candidate;
                        queue.ys[writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .int_.yOffset
                            + y;
                        writeIndex++;
                        if (writeIndex >= 1000) {
                            writeIndex = 0;
                        }
                    }
                }
                readIndex++;
                if (readIndex >= 1000) {
                    readIndex = 0;
                }
            } while (readIndex != writeIndex);
        }

    }
}
}
