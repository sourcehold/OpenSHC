#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using namespace OpenSHC::Map::LogicHelpers;

        // Copies the linkage bits of tile to its eight neighbours: a neighbour gets the bit pointing back at tile set
        // when tile links towards it, and cleared otherwise. Border tiles and blocked tiles are left alone.
        // FUNCTION: STRONGHOLDCRUSADER 0x00499DC0
        void PathFindingState::updatePathLinkageLayerAtTileForSomeLogicalReason(int tile, int y)
        {
            // fixme: four directions per pass, written out, and the passes counted in the parameter tile: a plain
            // loop over the eight directions costs 0.7 points (MSVC then counts the directions, not the passes);
            // a separate pass counter or an outer loop stepping by 4 changes the code as well
            int* pDirectionOffset;
            int neighbour;
            int backDirection;
            int const centerTile = tile;
            int backIndex = 4; // direction + 4, the opposite direction modulo 8
            int const linkage = (char)DAT_TileMapState::instance.PathLinkageLayer[tile];
            pDirectionOffset = DAT_TileMapState::instance.directionTranslationMatrix[y] + 1;
            // two passes of four directions, counted in tile (see the fixme above)
            tile = 2;
            do {
                neighbour = pDirectionOffset[-1] + centerTile;
                if ((DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState::instance.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backIndex - 4])
                        == 0) {
                        backDirection = backIndex % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = backIndex % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[0] + centerTile;
                if ((DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState::instance.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backIndex - 3])
                        == 0) {
                        backDirection = (backIndex + 1) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 1) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[1] + centerTile;
                if ((DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState::instance.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backIndex - 2])
                        == 0) {
                        backDirection = (backIndex + 2) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 2) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                neighbour = pDirectionOffset[2] + centerTile;
                if ((DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) == 0
                    && (DAT_TileMapState::instance.LogicLayer[neighbour]
                           & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                               | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                        == 0) {
                    if ((linkage & (char)DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backIndex - 1])
                        == 0) {
                        backDirection = (backIndex + 3) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            &= ~DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    } else {
                        backDirection = (backIndex + 3) % 8;
                        DAT_TileMapState::instance.PathLinkageLayer[neighbour]
                            |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[backDirection];
                    }
                }
                pDirectionOffset += 4;
                tile--;
                backIndex += 4;
            } while (tile != 0);
        }

    }
}
}
