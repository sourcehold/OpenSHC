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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B180
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AE00
        void TroopValueState::growAIInfoRing3()
        {
            for (int tile = 0; tile < countof(DAT_TileMapState.AIInfoLayer); ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] != Map::Enums::AIF_RING_2) {
                    continue;
                }
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                for (int direction = 0; direction < 4; ++direction) {
                    if (DAT_TileMapState
                            .AIInfoLayer[tile + DAT_TileMapState.directionTranslationMatrix[y][direction * 2]]
                        & Map::Enums::AIF_ANY_RING) {
                        continue;
                    }
                    DAT_PathFindingState.floodFillAIInfoLayerFlag(15,
                        DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.xOffset + x,
                        DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction * 2].int_.yOffset + y,
                        Map::Enums::AIF_RING_3);
                    break;
                }
            }
        }

    }
}
}
