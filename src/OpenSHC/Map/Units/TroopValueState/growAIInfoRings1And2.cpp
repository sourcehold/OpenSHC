#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/AIInfoFlag.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B060
        // FUNCTION: STRONGHOLDCRUSADER 0x0051ACE0
        void TroopValueState::growAIInfoRings1And2()
        {
            for (int tile = 0; tile < countof(DAT_TileMapState.AIInfoLayer); ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] != Map::Enums::AIF_RING_1) {
                    continue;
                }
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                for (int direction = 0; direction < 4; ++direction) {
                    if (!(DAT_TileMapState
                                .AIInfoLayer[tile + DAT_TileMapState.directionTranslationMatrix[y][direction * 2]]
                            & Map::Enums::AIF_ANY_RING)) {
                        DAT_PathFindingState.floodFillAIInfoLayerFlag(6,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.xOffset + x,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.yOffset + y,
                            Map::Enums::AIF_RING_2);
                        break;
                    }
                }
            }
            for (int tile = 0; tile < countof(DAT_TileMapState.AIInfoLayer); ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] == Map::Enums::AIF_RING_2) {
                    DAT_TileMapState.AIInfoLayer[tile] = Map::Enums::AIF_RING_1;
                }
            }
            for (int tile = 0; tile < countof(DAT_TileMapState.AIInfoLayer); ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] != Map::Enums::AIF_RING_1) {
                    continue;
                }
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                for (int direction = 0; direction < 4; ++direction) {
                    if (!(DAT_TileMapState
                                .AIInfoLayer[tile + DAT_TileMapState.directionTranslationMatrix[y][direction * 2]]
                            & Map::Enums::AIF_ANY_RING)) {
                        DAT_PathFindingState.floodFillAIInfoLayerFlag(10,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.xOffset + x,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.yOffset + y,
                            Map::Enums::AIF_RING_2);
                        break;
                    }
                }
            }
        }

    }
}
}
