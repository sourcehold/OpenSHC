#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/AIInfoFlag.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051F830
        // FUNCTION: STRONGHOLDCRUSADER 0x0051F4B0
        void TroopValueState::scanForSupportPoints()
        {
            DAT_TroopValueState.attackInfo.supportPoints = 0;
            for (int tile = 0; tile < countof(DAT_TileMapState.AIInfoLayer); ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] != Map::Enums::AIF_RING_1) {
                    continue;
                }
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                for (int direction = 0; direction < 4; ++direction) {
                    if ((DAT_TileMapState
                                .AIInfoLayer[DAT_TileMapState.directionTranslationMatrix[y][direction * 2] + tile]
                            & Map::Enums::AIF_ANY_RING)
                            != Map::Enums::AIF_RING_2
                        || (DAT_TileMapState
                                .RandomLayer[DAT_TileMapState.directionTranslationMatrix[y][direction * 2] + tile]
                            & 3)) {
                        continue;
                    }
                    int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                    BOOLEnum const hasSupportZoneFlag
                        = DAT_PathFindingState.findAIZoneWithFlags(SPSP_RADIUS, x, y, Map::Enums::AIF_SUPPORT_POINT);
                    if (hasSupportZoneFlag) {
                        continue;
                    }
                    DAT_TileMapState.AIInfoLayer[tile] |= Map::Enums::AIF_SUPPORT_POINT;
                    int const existingPointIndex = this->getSupportPointIndex(tile);
                    int const nextPointIndex = DAT_TroopValueState.attackInfo.supportPointsNext;
                    if (existingPointIndex) {
                        DAT_TroopValueState.attackInfo.supportPointsArray[existingPointIndex].lastSeenCounter
                            = DAT_TroopValueState.attackInfo.attackStageCounter;
                    } else {
                        DAT_TroopValueState.attackInfo
                            .supportPointsArray[DAT_TroopValueState.attackInfo.supportPointsNext]
                            .x = x;
                        DAT_TroopValueState.attackInfo.supportPointsArray[nextPointIndex].y = y;
                        DAT_TroopValueState.attackInfo.supportPointsArray[nextPointIndex].tile = tile;
                        DAT_TroopValueState.attackInfo.supportPointsArray[nextPointIndex].lastSeenCounter
                            = DAT_TroopValueState.attackInfo.attackStageCounter;
                    }
                    ++DAT_TroopValueState.attackInfo.supportPoints;
                    if (200 <= DAT_TroopValueState.attackInfo.supportPoints) {
                        return;
                    }
                    break;
                }
            }
        }

    }
}
}
