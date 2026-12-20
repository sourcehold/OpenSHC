#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"
#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BDFB0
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
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[6].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case Game::Resources::RT_WOOD:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_BOW:
                case Game::Resources::RT_CROSSBOW:
                case Game::Resources::RT_SPEAR:
                case Game::Resources::RT_PIKE:
                case Game::Resources::RT_MACE:
                case Game::Resources::RT_SWORD:
                case Game::Resources::RT_LEATHERARMOR:
                case Game::Resources::RT_IRONARMOR:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WEAPON_OR_ARMOUR;
                    break;
                case Game::Resources::RT_BREAD:
                case Game::Resources::RT_CHEESE:
                case Game::Resources::RT_MEAT:
                case Game::Resources::RT_APPLE:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_IRON:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_IRON;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_OTHER;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[17].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[17].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[17].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case Game::Resources::RT_WOOD:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_BOW:
                case Game::Resources::RT_CROSSBOW:
                case Game::Resources::RT_SPEAR:
                case Game::Resources::RT_PIKE:
                case Game::Resources::RT_MACE:
                case Game::Resources::RT_SWORD:
                case Game::Resources::RT_LEATHERARMOR:
                case Game::Resources::RT_IRONARMOR:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WEAPON_OR_ARMOUR;
                    break;
                case Game::Resources::RT_BREAD:
                case Game::Resources::RT_CHEESE:
                case Game::Resources::RT_MEAT:
                case Game::Resources::RT_APPLE:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_IRON:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_IRON;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_OTHER;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[5].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[5].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[5].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case Game::Resources::RT_WOOD:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_BOW:
                case Game::Resources::RT_CROSSBOW:
                case Game::Resources::RT_SPEAR:
                case Game::Resources::RT_PIKE:
                case Game::Resources::RT_MACE:
                case Game::Resources::RT_SWORD:
                case Game::Resources::RT_LEATHERARMOR:
                case Game::Resources::RT_IRONARMOR:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WEAPON_OR_ARMOUR;
                    break;
                case Game::Resources::RT_BREAD:
                case Game::Resources::RT_CHEESE:
                case Game::Resources::RT_MEAT:
                case Game::Resources::RT_APPLE:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_IRON:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_IRON;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_OTHER;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[7].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount]
                    = this->scenarioEvents[i].data.scenario.conditions[7].subType;
                int const index = this->objectiveGoodsCount;
                this->objectiveGoodsSurplus[index]
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .currentResources[this->objectiveGoodsType[index]]
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[7].value);
                switch (this->objectiveGoodsType[this->objectiveGoodsCount]) {
                case Game::Resources::RT_WOOD:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_BOW:
                case Game::Resources::RT_CROSSBOW:
                case Game::Resources::RT_SPEAR:
                case Game::Resources::RT_PIKE:
                case Game::Resources::RT_MACE:
                case Game::Resources::RT_SWORD:
                case Game::Resources::RT_LEATHERARMOR:
                case Game::Resources::RT_IRONARMOR:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WEAPON_OR_ARMOUR;
                    break;
                case Game::Resources::RT_BREAD:
                case Game::Resources::RT_CHEESE:
                case Game::Resources::RT_MEAT:
                case Game::Resources::RT_APPLE:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_WOOD_OR_FOOD;
                    break;
                case Game::Resources::RT_IRON:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_IRON;
                    break;
                default:
                    this->objectiveGoodsScore[this->objectiveGoodsCount]
                        = this->objectiveGoodsSurplus[this->objectiveGoodsCount] * MSNS_PER_SURPLUS_OTHER;
                    break;
                }
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[4].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount] = 15;
                this->objectiveGoodsSurplus[this->objectiveGoodsCount]
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[15]
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[4].value);
                this->objectiveGoodsScore[this->objectiveGoodsCount]
                    = this->objectiveGoodsSurplus[this->objectiveGoodsCount];
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
            if (this->scenarioEvents[i].data.scenario.conditions[1].enabled) {
                this->objectiveGoodsType[this->objectiveGoodsCount] = -1;
                this->objectiveGoodsSurplus[this->objectiveGoodsCount]
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentPopulation
                    - this->getDifficultyMultipliedValue(this->scenarioEvents[i].data.scenario.conditions[1].value);
                this->objectiveGoodsScore[this->objectiveGoodsCount]
                    = this->objectiveGoodsSurplus[this->objectiveGoodsCount];
                if (this->objectiveGoodsSurplus[this->objectiveGoodsCount] > 0) {
                    this->objectiveGoodsCount++;
                }
            }
        }
        this->monthsRemaining = 0;
        this->timeBonusScore = 0;
        if (deadlineYear != 0) {
            int const months
                = (deadlineYear - DAT_GameState.mapAndTime.year) * 12 - DAT_GameState.mapAndTime.month + deadlineMonth;
            this->monthsRemaining = months > 0 ? months : 0;
            this->timeBonusScore = this->monthsRemaining * MSNS_PER_MONTH_REMAINING;
        }
        this->missionScore = this->timeBonusScore;
        this->missionScore
            += DAT_MissionAestheticsDefinedData.MissionScoreByDifficulty[DAT_GameState.mapAndTime.difficulty];
        for (int i = 0; i < this->objectiveGoodsCount; i++) {
            this->missionScore += this->objectiveGoodsScore[i];
        }
        this->troopSurvivalScore = 0;
        // the original reads the global instance here rather than this
        if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION
            || (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP && (int)DAT_MapPropertiesState.SEC_U3_MapType2_1 < 2)) {
            int surviving = 0;
            for (int i = 1; i < OPENSHC_MAX_UNITS; i++) {
                if (DAT_UnitsState.units[i].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState.units[i].owner == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_UnitsState.units[i].isSelectable_OR_matchTime != 0) {
                    surviving += DAT_TroopValueState.getValueOfTroopType(
                        (Map::Units::UnitType)DAT_UnitsState.units[i].unitType);
                }
            }
            int const lost = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].weightedLosses;
            int const total = lost + surviving;
            if (total != 0) {
                this->troopLossPercent = lost * 100 / total;
                this->troopSurvivalScore = (100 - this->troopLossPercent) * MSNS_PER_TROOP_SURVIVAL_PERCENT;
                this->missionScore += this->troopSurvivalScore;
            }
        }
        if (DAT_GameCore.mapU4Int1) {
            int surviving = 0;
            for (int i = 1; i < OPENSHC_MAX_UNITS; i++) {
                if (DAT_UnitsState.units[i].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState.units[i].owner == 1 && DAT_UnitsState.units[i].isSelectable_OR_matchTime != 0) {
                    surviving += DAT_TroopValueState.getValueOfTroopType(
                        (Map::Units::UnitType)DAT_UnitsState.units[i].unitType);
                }
            }
            this->enemyTroopValueSurviving = surviving;
            int const lost = DAT_GameState.playerDataArray[2].weightedLosses;
            this->enemyTroopValueLost = lost;
            this->enemyTroopValueTotal = lost + surviving;
        }
    }
}
}
