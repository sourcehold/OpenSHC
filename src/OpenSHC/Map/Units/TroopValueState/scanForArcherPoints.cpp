#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/AIInfoFlag.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051F340
        void TroopValueState::scanForArcherPoints()
        {
            int _searchRadius;
            DAT_TroopValueState::instance.attackInfo.archerPoints = 0;
            if (DAT_TroopValueState::instance.attackInfo.archerPointCountPrev < 0) {
                _searchRadius = 8;
            } else if (DAT_TroopValueState::instance.attackInfo.archerPointCountPrev < 2) {
                _searchRadius = 5;
            } else if (DAT_TroopValueState::instance.attackInfo.archerPointCountPrev < 4) {
                _searchRadius = 6;
            } else if (DAT_TroopValueState::instance.attackInfo.archerPointCountPrev < 8) {
                _searchRadius = 7;
            } else if (DAT_TroopValueState::instance.attackInfo.archerPointCountPrev < 20) {
                _searchRadius = 8;
            } else {
                _searchRadius = 10;
            }
            for (int tile = 0; tile < countof(DAT_TileMapState::instance.AIInfoLayer); ++tile) {
                if (DAT_TileMapState::instance.AIInfoLayer[tile] == Map::Enums::AIF_RING_2) {
                    uint const y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
                    for (int _direction = 0; _direction < 4; ++_direction) {
                        int const neighbour
                            = DAT_TileMapState::instance.directionTranslationMatrix[y][_direction * 2] + tile;
                        if ((DAT_TileMapState::instance.AIInfoLayer[neighbour] & Map::Enums::AIF_ANY_RING)
                                == Map::Enums::AIF_RING_3
                            && !(DAT_TileMapState::instance.RandomLayer[neighbour] & 3)) {
                            uint const x = tile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile;
                            BOOLEnum hasArcherZoneFlag
                                = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findAIZoneWithFlags,
                                    DAT_PathFindingState::ptr)(_searchRadius, x, y, Map::Enums::AIF_ARCHER_POINT);
                            if (!hasArcherZoneFlag) {
                                DAT_TileMapState::instance.AIInfoLayer[tile] |= Map::Enums::AIF_ARCHER_POINT;
                                int _existingPointIndex = MACRO_CALL_MEMBER(
                                    Map::Units::TroopValueState_Func::findOrReserveArcherPointSlot, this)(tile);
                                int const _nextPointIndex = DAT_TroopValueState::instance.attackInfo.archerPointsNext;
                                if (_existingPointIndex) {
                                    DAT_TroopValueState::instance.attackInfo.archerPointArray[_existingPointIndex]
                                        .lastSeenCounter = DAT_TroopValueState::instance.attackInfo.someCounter1;
                                } else {
                                    DAT_TroopValueState::instance.attackInfo
                                        .archerPointArray[DAT_TroopValueState::instance.attackInfo.archerPointsNext]
                                        .x = x;
                                    DAT_TroopValueState::instance.attackInfo.archerPointArray[_nextPointIndex].y = y;
                                    DAT_TroopValueState::instance.attackInfo.archerPointArray[_nextPointIndex].tile
                                        = tile;
                                    DAT_TroopValueState::instance.attackInfo.archerPointArray[_nextPointIndex]
                                        .lastSeenCounter = DAT_TroopValueState::instance.attackInfo.someCounter1;
                                }
                                DAT_TroopValueState::instance.attackInfo.archerPoints++;
                                if (countof(DAT_TroopValueState::instance.attackInfo.archerPointArray) - 1
                                    <= DAT_TroopValueState::instance.attackInfo.archerPoints) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            DAT_TroopValueState::instance.attackInfo.archerPointCountPrev
                = DAT_TroopValueState::instance.attackInfo.archerPoints;
        }

    }
}
}
