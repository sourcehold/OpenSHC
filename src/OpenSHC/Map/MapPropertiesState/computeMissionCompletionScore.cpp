#include "../../Map.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::GameMode2;
    using Game::ScenarioEvents::Enums::SET_LOSE;
    using Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE;
    using Game::ScenarioEvents::Enums::SET_WIN;
    using Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE;
    using Map::Units::UnitLogicState;

    // FUNCTION: STRONGHOLDCRUSADER 0x004BDE40
    void MapPropertiesState::computeMissionCompletionScore()
    {
        int deadlineMonth = 0;
        int deadlineYear = 0;
        this->missionScore = 0xffffffff;
        this->objectiveGoodsCount = 0;
        for (int i = 0; i < this->eventsCount; i++) {
            // a goal with a time limit sets the deadline
            if (this->scenarioEvents[i].header.tl_type == 3
                && (this->scenarioEvents[i].data.scenario.scenarioEventType == SET_LOSE
                    || this->scenarioEvents[i].data.scenario.scenarioEventType == SET_LOSE_AND_MESSAGE)
                && this->scenarioEvents[i].data.scenario.conditions[0].enabled) {
                deadlineMonth = this->scenarioEvents[i].header.month;
                deadlineYear = this->scenarioEvents[i].header.year;
            }
            if (this->scenarioEvents[i].header.tl_type != 3
                || (this->scenarioEvents[i].data.scenario.scenarioEventType != SET_WIN
                    && this->scenarioEvents[i].data.scenario.scenarioEventType != SET_WIN_AND_MESSAGE)) {
                continue;
            }
            // only the last win condition counts
            bool superseded = false;
            for (int later = i + 1; later < this->eventsCount; later++) {
                if (this->scenarioEvents[later].header.tl_type == 3
                    && (this->scenarioEvents[later].data.scenario.scenarioEventType == SET_WIN
                        || this->scenarioEvents[later].data.scenario.scenarioEventType == SET_WIN_AND_MESSAGE)) {
                    superseded = true;
                    break;
                }
            }
            if (superseded) {
                continue;
            }
            if (this->scenarioEvents[i].data.scenario.conditions[6].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[6].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[6].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case 2:
                case 10:
                case 11:
                case 12:
                case 13:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 5;
                    break;
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 50;
                    break;
                case 6:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 20;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 10;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[17].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[17].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[17].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case 2:
                case 10:
                case 11:
                case 12:
                case 13:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 5;
                    break;
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 50;
                    break;
                case 6:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 20;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 10;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[5].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[5].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[5].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case 2:
                case 10:
                case 11:
                case 12:
                case 13:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 5;
                    break;
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 50;
                    break;
                case 6:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 20;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 10;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[7].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[7].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[7].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case 2:
                case 10:
                case 11:
                case 12:
                case 13:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 5;
                    break;
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 50;
                    break;
                case 6:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 20;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * 10;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[4].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount] = 0xf;
                this->objectiveGoodsSurplus[this->objectiveGoodsCount]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[0xf]
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[4].value);
                this->objectiveGoodsScore[this->objectiveGoodsCount]
                    = this->objectiveGoodsSurplus[this->objectiveGoodsCount];
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[1].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount] = -1;
                this->objectiveGoodsSurplus[this->objectiveGoodsCount]
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentPopulation
                    - MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                        this->scenarioEvents[i].data.scenario.conditions[1].value);
                this->objectiveGoodsScore[this->objectiveGoodsCount]
                    = this->objectiveGoodsSurplus[this->objectiveGoodsCount];
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount = this->objectiveGoodsCount + 1;
                }
            }
        }
        this->monthsRemaining = 0;
        this->timeBonusScore = 0;
        if (deadlineYear != 0) {
            int const months = (deadlineYear - DAT_GameState::instance.mapAndTime.year) * 12
                - DAT_GameState::instance.mapAndTime.month + deadlineMonth;
            this->monthsRemaining = months > 0 ? months : 0;
            this->timeBonusScore = this->monthsRemaining * 100;
        }
        this->missionScore = this->timeBonusScore;
        this->missionScore = this->missionScore
            + DAT_MissionAestheticsDefinedData::instance
                  .MissionScoreByDifficulty[DAT_GameState::instance.mapAndTime.difficulty];
        for (int i = 0; i < this->objectiveGoodsCount; i++) {
            this->missionScore = this->missionScore + this->objectiveGoodsScore[i];
        }
        this->troopSurvivalScore = 0;
        // the original reads the global instance here rather than this
        if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION
            || (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk
                && (int)DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 < 2)) {
            int surviving = 0;
            for (int i = 1; i < 2500; i++) {
                if (DAT_UnitsState::instance.units[i].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState::instance.units[i].owner == DAT_GameSynchronyState::instance.currentPlayerSlotID
                    && DAT_UnitsState::instance.units[i].isSelectable_OR_matchTime != 0) {
                    surviving = surviving
                        + MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getValueOfTroopType,
                            DAT_TroopValueState::ptr)((Map::Units::UnitType)DAT_UnitsState::instance.units[i].unitType);
                }
            }
            int const lost
                = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                      .weightedLosses;
            int const total = lost + surviving;
            if (total != 0) {
                this->troopLossPercent = lost * 100 / total;
                this->troopSurvivalScore = (100 - this->troopLossPercent) * 100;
                this->missionScore = this->missionScore + this->troopSurvivalScore;
            }
        }
        if (DAT_GameCore::instance.mapU4Int1) {
            int surviving = 0;
            for (int i = 1; i < 2500; i++) {
                if (DAT_UnitsState::instance.units[i].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState::instance.units[i].owner == 1
                    && DAT_UnitsState::instance.units[i].isSelectable_OR_matchTime != 0) {
                    surviving = surviving
                        + MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::getValueOfTroopType,
                            DAT_TroopValueState::ptr)((Map::Units::UnitType)DAT_UnitsState::instance.units[i].unitType);
                }
            }
            this->enemyTroopValueSurviving = surviving;
            int const lost = DAT_GameState::instance.playerDataArray[2].weightedLosses;
            this->enemyTroopValueLost = lost;
            this->enemyTroopValueTotal = lost + surviving;
        }
    }
}
}
