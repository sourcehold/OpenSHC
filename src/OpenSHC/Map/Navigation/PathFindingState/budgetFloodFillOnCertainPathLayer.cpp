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
            for (; readIndex != writeIndex;) {
                uint const tile = queue.tiles[readIndex];
                if (tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return;
                }
                if (writeIndex >= budget) {
                    return;
                }
                if (writeIndex >= countof(queue.tiles) - 1) {
                    return;
                }
                x = queue.xs[readIndex];
                y = queue.ys[readIndex];
                DAT_TileMapState::instance.CertainPathLayer[tile] = (short)marker;
                for (int direction = 0; direction < CD_UPPER_LIMIT; direction++) {
                    uint const candidate = DAT_TileMapState::instance.directionTranslationMatrix[y][direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[candidate] != this->searchGeneration) {
                        budget--;
                        continue;
                    }
                    // through a pointer the element is read once and kept (a short local is read from the layer again
                    // for the second test, which costs the register y lives in)
                    short* const pCertain = &DAT_TileMapState::instance.CertainPathLayer[candidate];
                    if (*pCertain == marker) {
                        budget--;
                    } else if (*pCertain > 0) {
                        queue.tiles[writeIndex] = candidate;
                        queue.xs[writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .int_.xOffset
                            + x;
                        queue.ys[writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .int_.yOffset
                            + y;
                        writeIndex++;
                        *pCertain = (short)marker;
                        if (writeIndex >= countof(queue.tiles)) {
                            writeIndex = 0;
                        }
                    }
                }
                readIndex++;
                if (readIndex >= countof(queue.tiles)) {
                    readIndex = 0;
                }
            }
        }

    }
}
}
