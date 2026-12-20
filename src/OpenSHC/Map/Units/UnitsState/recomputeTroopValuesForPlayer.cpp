#include "../UnitsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00532FC0
        // FUNCTION: STRONGHOLDCRUSADER 0x00532BA0
        void UnitsState::recomputeTroopValuesForPlayer(int playerID)
        {
            int const _campfireX = DAT_GameState.playerDataArray[playerID]
                                       .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                       .xEntry;
            int const _campfireY = DAT_GameState.playerDataArray[playerID]
                                       .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                       .yEntry;
            DAT_GameState.playerDataArray[playerID].enemies = 0;
            DAT_GameState.playerDataArray[playerID].totalEnemyUnitsCount = 0;
            DAT_GameState.playerDataArray[playerID].sumOfTotalEnemyUnitsCount = 0;
            for (int i = 1; i < 9; ++i) {
                DAT_GameState.playerDataArray[playerID].totalEnemyTroopValueByPlayerID[i] = 0;
            }
            DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue = 0;
            DAT_GameState.playerDataArray[playerID].totalTeamTroopValue = 0;
            DAT_GameState.playerDataArray[playerID].totalEnemyRangedTroopValue = 0;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY && playerID != 0
                && DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                return;
            }
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_GameState.playerDataArray[playerID].enemyIDArray), '\0',
                DAT_GameState.playerDataArray[playerID].enemyIDArray);
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[unitID].dying != 0) {
                    continue;
                }
                if (this->units[unitID].isHidden != 0) {
                    continue;
                }
                if (DAT_GameState.mapAndTime.playerTeams[this->units[unitID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                    if (this->units[unitID].isSelectable_OR_matchTime == 0) {
                        continue;
                    }
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        _campfireX, _campfireY, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
                    if (DAT_DirectionAlgorithmState.distanceHigh < TRVR_AROUND_CAMPFIRE) {
                        DAT_GameState.playerDataArray[playerID].totalTeamTroopValue
                            += DAT_TroopValueState.getValueOfTroopType(
                                (UnitType)(short)DAT_UnitsState.units[unitID].unitType);
                    }
                    continue;
                }
                /* unit not in our team */
                switch (this->units[unitID].unitType) {
                case OpenSHC::Map::Units::UT_TRADER:
                case OpenSHC::Map::Units::UT_TRADERHORSE:
                case OpenSHC::Map::Units::UT_CAMELSHBEAR:
                case OpenSHC::Map::Units::UT_GHOST:
                case OpenSHC::Map::Units::UT_MOTHER:
                case OpenSHC::Map::Units::UT_CHILD:
                    continue;
                }
                /* neutral units are listed as enemies but carry no troop value */
                if (this->units[unitID].owner != 0) {
                    switch (this->units[unitID].unitType) {
                    case OpenSHC::Map::Units::UT_S_CATAPULT:
                    case OpenSHC::Map::Units::UT_S_TREBUCHET:
                    case OpenSHC::Map::Units::UT_S_MANGONEL:
                    case OpenSHC::Map::Units::UT_S_TOWER:
                    case OpenSHC::Map::Units::UT_S_SHIELD:
                    case OpenSHC::Map::Units::UT_S_BALLISTA:
                    case OpenSHC::Map::Units::UT_S_FBALLISTA:
                        /* count of currently manning engineers */
                        if (this->units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0) {
                            continue;
                        }
                    }
                    if (this->units[unitID].isSelectable_OR_matchTime != 0) {
                        DAT_GameState.playerDataArray[playerID].totalEnemyUnitsCount += 1;
                        DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                            _campfireX, _campfireY, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y);
                        if (DAT_DirectionAlgorithmState.distanceHigh < TRVR_AROUND_CAMPFIRE) {
                            int const _owner = DAT_UnitsState.units[unitID].owner;
                            if (DAT_GameSynchronyState.currentPlayerFullIDArray[_owner] != -1
                                || DAT_GameSynchronyState.currentAIArray[_owner] == 0
                                || DAT_UnitsState.units[unitID].siegeTargetPlayerID == playerID) {
                                DAT_GameState.playerDataArray[playerID]
                                    .totalEnemyTroopValueByPlayerID[DAT_UnitsState.units[unitID].owner]
                                    += DAT_TroopValueState.getValueOfTroopType(
                                        (UnitType)(short)DAT_UnitsState.units[unitID].unitType);
                                DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue
                                    += DAT_TroopValueState.getValueOfTroopType(
                                        (UnitType)(short)DAT_UnitsState.units[unitID].unitType);
                                if (DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_E_ARCHER
                                    && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_E_XBOW
                                    && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_A_ARCHER
                                    && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_A_SLINGER
                                    && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_A_HARCHER
                                    && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_A_FIRETHROWER) {
                                    DAT_GameState.playerDataArray[playerID].totalEnemyRangedTroopValue
                                        += DAT_TroopValueState.getValueOfTroopType(
                                            (UnitType)(short)DAT_UnitsState.units[unitID].unitType);
                                }
                            }
                        }
                    } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                        DAT_GameState.playerDataArray[playerID].totalEnemyUnitsCount += 1;
                    }
                }
                int _enemySlot = DAT_GameState.playerDataArray[playerID].enemies;
                if (_enemySlot >= OPENSHC_MAX_NOTICED_ENEMIES - 1) {
                    int const _randomSlot = SEC_RNG.currentNumber2 % OPENSHC_MAX_NOTICED_ENEMIES;
                    SEC_RNG.nextRandomNumber2();
                    if (_randomSlot >= OPENSHC_MAX_NOTICED_ENEMIES - 1) {
                        continue;
                    }
                    _enemySlot = _randomSlot;
                } else {
                    DAT_GameState.playerDataArray[playerID].enemies = _enemySlot + 1;
                }
                DAT_GameState.playerDataArray[playerID].enemyIDArray[_enemySlot] = unitID;
                DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[playerID][_enemySlot]
                    = DAT_UnitsState.units[unitID].uid;
            }
            DAT_GameState.playerDataArray[playerID].sumOfTotalEnemyUnitsCount
                += DAT_GameState.playerDataArray[playerID].totalEnemyUnitsCount;
        }

    }
}
}
