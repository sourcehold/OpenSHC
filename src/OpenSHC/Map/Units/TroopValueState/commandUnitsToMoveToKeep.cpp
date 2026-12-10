#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Buildings::BuildingTypeShort;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051C800
        void TroopValueState::commandUnitsToMoveToKeep()
        {
            uint y1;
            uint x1;
            int _playerID = DAT_TroopValueState::instance.attackInfo.pitchRelatedPlayerID;
            int const _keep = DAT_GameState::instance.playerDataArray[_playerID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                  .id;
            if (_keep > 0) {
                BuildingTypeShort _buildingType = DAT_BuildingsState::instance.buildings[_keep].buildingType;
                if (_buildingType == Map::Buildings::BT_MANORHOUSE) {
                    x1 = DAT_BuildingsState::instance.buildings[_keep].x + 3;
                    y1 = DAT_BuildingsState::instance.buildings[_keep].y + 8;
                } else if (_buildingType == Map::Buildings::BT_STONEKEEP) {
                    x1 = DAT_BuildingsState::instance.buildings[_keep].x + 3;
                    y1 = DAT_BuildingsState::instance.buildings[_keep].y + 3;
                } else if (_buildingType == Map::Buildings::BT_STRONGHOLD) {
                    x1 = DAT_BuildingsState::instance.buildings[_keep].x + 3;
                    y1 = DAT_BuildingsState::instance.buildings[_keep].y + 3;
                } else if (_buildingType == Map::Buildings::BT_KEEPFOUR) {
                    x1 = DAT_BuildingsState::instance.buildings[_keep].x + 4;
                    y1 = DAT_BuildingsState::instance.buildings[_keep].y + 4;
                } else if (_buildingType == Map::Buildings::BT_KEEPFIVE) {
                    x1 = DAT_BuildingsState::instance.buildings[_keep].x + 5;
                    y1 = DAT_BuildingsState::instance.buildings[_keep].y + 5;
                } else {
                    return;
                }
                int const _swordsTribe = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribe,
                    DAT_TribesState::ptr)(DAT_TroopValueState::instance.attackInfo.pitchRelatedPlayerID, 0);
                DAT_TribesState::instance.tribes[_swordsTribe].tribeType = AI::Tribes::AITT_SWORDSMEN;
                int const _archersTribe
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribe, DAT_TribesState::ptr)(_playerID, 0);
                DAT_TribesState::instance.tribes[_archersTribe].tribeType = AI::Tribes::AITT_ARCHERS;
                for (int unitID = 1; unitID < DAT_UnitsState::instance.maxUnitCount; ++unitID) {
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_INVISIBLE) {
                        continue;
                    }
                    if (!MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getPlayerNot1AndHasKeep, this)(
                            DAT_UnitsState::instance.units[unitID].owner)) {
                        continue;
                    }
                    if (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_MACE
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_SWORD
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_SPEAR) {
                        if (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_ARCHER
                            && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_XBOW) {
                            continue;
                        }
                        if (DAT_TileMapState::instance.LogicLayer[DAT_UnitsState::instance.units[unitID].tile]
                            & (Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE | Map::LogicHelpers::L_WALL_OR_GATEHOUSE)) {
                            continue;
                        }
                    }
                    MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                        DAT_DirectionAlgorithmState::ptr)(
                        DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, x1, y1);
                    if (DAT_DirectionAlgorithmState::instance.distanceHigh >= 30) {
                        continue;
                    }
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::removeUnitFromTribe, DAT_TribesState::ptr)(
                        unitID, DAT_UnitsState::instance.units[unitID].tribeID);
                    if (DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_E_SWORD) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, _swordsTribe);
                    } else {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, _archersTribe);
                    }
                }
                if (DAT_TribesState::instance.tribes[_swordsTribe].size <= 0) {
                    DAT_TribesState::instance.tribes[_swordsTribe].tribeState = Map::Enums::TS_DISBANDED;
                } else {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                        _swordsTribe, x1, y1 + 1, 0, 0, Map::Units::Instructions::UMSE_0);
                }
                if (DAT_TribesState::instance.tribes[_archersTribe].size <= 0) {
                    DAT_TribesState::instance.tribes[_archersTribe].tribeState = Map::Enums::TS_DISBANDED;
                } else {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                        _archersTribe, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                }
            }
        }

    }
}
}
