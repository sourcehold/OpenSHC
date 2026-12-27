#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051F6C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051F340
        void TroopValueState::scanForArcherPoints()
        {
            int _searchRadius;
            DAT_TroopValueState.attackInfo.archerPoints = 0;
            if ((int)DAT_TroopValueState.attackInfo.archerPointCountPrev < 0) {
                _searchRadius = APSP_RADIUS_NO_PREVIOUS_COUNT;
            } else if ((int)DAT_TroopValueState.attackInfo.archerPointCountPrev < APSP_COUNT_1) {
                _searchRadius = APSP_RADIUS_BELOW_COUNT_1;
            } else if ((int)DAT_TroopValueState.attackInfo.archerPointCountPrev < APSP_COUNT_2) {
                _searchRadius = APSP_RADIUS_BELOW_COUNT_2;
            } else if ((int)DAT_TroopValueState.attackInfo.archerPointCountPrev < APSP_COUNT_3) {
                _searchRadius = APSP_RADIUS_BELOW_COUNT_3;
            } else if ((int)DAT_TroopValueState.attackInfo.archerPointCountPrev < APSP_COUNT_4) {
                _searchRadius = APSP_RADIUS_BELOW_COUNT_4;
            } else {
                _searchRadius = APSP_RADIUS_MANY;
            }
            for (int tile = 0; tile < 80400; ++tile) {
                if (DAT_TileMapState.AIInfoLayer[tile] == '') {
                    uint const y = (uint)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                    for (int _direction = 0; _direction < 4; ++_direction) {
                        int const neighbour = DAT_TileMapState.directionTranslationMatrix[y][_direction * 2] + tile;
                        if ((DAT_TileMapState.AIInfoLayer[neighbour] & 0xf) == 4
                            && !(DAT_TileMapState.RandomLayer[neighbour] & 3)) {
                            uint const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                            BOOLEnum hasArcherZoneFlag
                                = DAT_PathFindingState.findAIZoneWithFlags(_searchRadius, x, y, 16);
                            if (!hasArcherZoneFlag) {
                                DAT_TileMapState.AIInfoLayer[tile] |= 0x10;
                                int _existingPointIndex = this->findOrReserveArcherPointSlot(tile);
                                int const _nextPointIndex = DAT_TroopValueState.attackInfo.archerPointsNext;
                                if (_existingPointIndex) {
                                    DAT_TroopValueState.attackInfo.archerPointArray[_existingPointIndex].lastSeenCounter
                                        = DAT_TroopValueState.attackInfo.attackStageCounter;
                                } else {
                                    DAT_TroopValueState.attackInfo
                                        .archerPointArray[DAT_TroopValueState.attackInfo.archerPointsNext]
                                        .x = x;
                                    DAT_TroopValueState.attackInfo.archerPointArray[_nextPointIndex].y = y;
                                    DAT_TroopValueState.attackInfo.archerPointArray[_nextPointIndex].tile = tile;
                                    DAT_TroopValueState.attackInfo.archerPointArray[_nextPointIndex].lastSeenCounter
                                        = DAT_TroopValueState.attackInfo.attackStageCounter;
                                }
                                DAT_TroopValueState.attackInfo.archerPoints++;
                                if (200 <= DAT_TroopValueState.attackInfo.archerPoints) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            DAT_TroopValueState.attackInfo.archerPointCountPrev = DAT_TroopValueState.attackInfo.archerPoints;
        }

    }
}
}
