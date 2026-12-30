#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"
#include "OpenSHC/Game/ScenarioEvents/ScenarioEventCondition.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using Audio::SFX::SoundEffectID;
    using DE::SHCDE::eTextSections;
    using Game::GameMode;
    using Game::GameMode2;
    using Game::ScenarioEvents::ScenarioEventCondition;
    using Game::ScenarioEvents::Enums::SET_APPLE_BLIGHT;
    using Game::ScenarioEvents::Enums::SET_ARCHERS;
    using Game::ScenarioEvents::Enums::SET_AUTO_BINKS_OFF;
    using Game::ScenarioEvents::Enums::SET_AUTO_BINKS_ON;
    using Game::ScenarioEvents::Enums::SET_BANDITS;
    using Game::ScenarioEvents::Enums::SET_CEDE_CASTLE;
    using Game::ScenarioEvents::Enums::SET_CROSSBOW_AVAILABLE;
    using Game::ScenarioEvents::Enums::SET_FIRE;
    using Game::ScenarioEvents::Enums::SET_HOPS_WEEVIL;
    using Game::ScenarioEvents::Enums::SET_JESTER;
    using Game::ScenarioEvents::Enums::SET_LION_ATTACK;
    using Game::ScenarioEvents::Enums::SET_LION_AWAKES;
    using Game::ScenarioEvents::Enums::SET_LION_SLEEPS;
    using Game::ScenarioEvents::Enums::SET_LOSE;
    using Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE;
    using Game::ScenarioEvents::Enums::SET_MAD_COWS;
    using Game::ScenarioEvents::Enums::SET_MARRIAGE;
    using Game::ScenarioEvents::Enums::SET_MISSION_SPECIAL;
    using Game::ScenarioEvents::Enums::SET_PLAGUE;
    using Game::ScenarioEvents::Enums::SET_RABBIT_EXPLOSION;
    using Game::ScenarioEvents::Enums::SET_THEFT_FROM_GRANARY;
    using Game::ScenarioEvents::Enums::SET_TIME_OFF;
    using Game::ScenarioEvents::Enums::SET_TIME_ON;
    using Game::ScenarioEvents::Enums::SET_TRAVELING_FAIR;
    using Game::ScenarioEvents::Enums::SET_TREE_FUNGUS;
    using Game::ScenarioEvents::Enums::SET_TURN_OFF_REPEATING_INVASIONS;
    using Game::ScenarioEvents::Enums::SET_WHEAT_DISEASE;
    using Game::ScenarioEvents::Enums::SET_WIN;
    using Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE;
    using Map::MappersEnum;
    using Map::MapType2;
    using Map::Buildings::BuildingLogicalState;
    using Map::Buildings::BuildingType;
    using Map::Buildings::BuildingTypeShort;
    using Map::Units::UnitLogicState;
    using Map::Units::UnitType;
    using Map::Units::UnitTypeInt;
    using Map::Units::UnitTypeShort;
    using Map::Units::Instructions::UnitMatchSpeedEnum;
    using UI::Enums::BuildingsAndStatusMenuTabType;
    using UI::Enums::BuildMenuTabType;
    using UI::Enums::DisplayElementID;
    using UI::Enums::MenuModalType;
    using UI::Enums::MenuViewType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C3310
    // FUNCTION: STRONGHOLDCRUSADER 0x004C31A0
    void MapPropertiesState::processSingleplayerEvents()
    {
        int _eventIndex;
        int _subIndex;
        int signpostIndex = 0;
        int const signpostCount = DAT_GameState.mapAndTime.signpostsMapEdgeDataCounter;
        int _previousScenarioEventIndex = -1;
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
            if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                this->updateMilitaryCampaignMissionState();
            }
            return;
        }

        if ((DAT_GameCore.gameMode_2 != Game::GM_EDITOR) && (DAT_GameCore.gameMode_2 != Game::GM_SIEGE_THAT)) {
            if (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL) {
                OpenSHC::UI::Tutorial::UpdateTutorialStepAndProgress();
            }
            if (DAT_GameCore.section1095 != 1) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
                    if (DAT_BinkControlState.binkObjPtrArray[1] == (HBINK)0
                        && !DAT_VideoBikQueue.storedMessages_0x924) {
                        DAT_GameState.mapAndTime.gameEndCountdown--;
                    }
                    if (DAT_GameState.mapAndTime.gameEndCountdown != 0) {
                        return;
                    }
                    DAT_VideoBikQueue.storedMessages_0x924 = 0;
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuTextInputState.savedTextArrayIndex = 9;
                    DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                    if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                            == 1) {
                            DAT_GameCore.incrementMissionProgress();
                            DAT_GameCore.section1066 = 2;
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                            == 2) {
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_GAME_LOST, 0);
                            DAT_GameCore.section1066 = 0;
                        }
                        UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    } else if (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                            == 1) {
                            DAT_GameCore.incrementMission();
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                            == 2) {
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_GAME_LOST, 0);
                        }
                        UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    } else if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP) {
                        if (DAT_GameCore.isTestingEditorMap) {
                            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                            OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                                MenuItemActionHandler_General_ConfirmationDialogAnswer(22);
                        } else {
                            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                                == 1) {
                                if ((int)DAT_MapPropertiesState.SEC_U3_MapType2_1 < 2) {
                                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
                                } else {
                                    DAT_GameCore.section1095 = 1;
                                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 47;
                                    DAT_MenuTextInputState.activateModalDialogAndClearText(UI::Enums::MMT_QUIT_DIALOG);
                                }
                            }
                            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState
                                == 2) {
                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_GAME_LOST, 0);
                            }
                            DAT_GameCore.section1066 = 2;
                        }
                    }
                    UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    return;
                } else {
                    if ((this->SEC_Section1081) && (0 < this->SEC_Section1080)) {
                        this->SEC_Section1080--;
                    }
                    if (DAT_GameState.mapAndTime.startOfDay) {
                        if (DAT_GameCore.forceCurrentPlayerWin) {
                            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState = 1;
                            DAT_GameCore.forceCurrentPlayerWin = 0;
                            DAT_GameState.mapAndTime.gameEndCountdown = 10;
                            return;
                        }
                        for (int timer = 0; timer < countof(DAT_GameState.mapAndTime.scenarioEventTimers); ++timer) {
                            if (DAT_GameState.mapAndTime.scenarioEventTimers[timer] != 0) {
                                DAT_GameState.mapAndTime.scenarioEventTimers[timer]++;
                                if (DAT_GameState.mapAndTime.scenarioEventTimers[timer] > 1200) {
                                    DAT_GameState.mapAndTime.scenarioEventTimers[timer] = 0;
                                }
                            }
                        }
                        int invasionWaveSlot[9];
                        int invasionVideoPlayed[9];
                        int invasionTribeCount[9];
                        for (int player = 0; player < countof(invasionWaveSlot); ++player) {
                            invasionWaveSlot[player] = -1;
                        }
                        int savedInvasionCount = DAT_TroopValueState.attackInfo.inv_count;
                        for (int player = 0; player < countof(invasionVideoPlayed); ++player) {
                            invasionVideoPlayed[player] = 0;
                            invasionTribeCount[player] = 0;
                        }
                        if ((((DAT_GameState.mapAndTime.month == this->SEC_StartingMonth)
                                 && (DAT_GameState.mapAndTime.year == this->SEC_StartingYear + 1))
                                && (DAT_GameState.gameTicksLoadBalancer == 1))
                            && !DAT_GameState.mapAndTime.week) {
                            BOOLEnum hasFireEvent = FALSE;
                            for (int event = 0; event < this->eventsCount; ++event) {
                                if (this->scenarioEvents[event].header.tl_type == 3
                                    && this->scenarioEvents[event].data.scenario.scenarioEventType == SET_FIRE) {
                                    hasFireEvent = TRUE;
                                }
                            }
                            if (hasFireEvent) {
                                // a fire event without a well: warn the player
                                bool hasWell = false;
                                for (int buildingID = 0; buildingID < DAT_BuildingsState.maxBuildingsCount;
                                    buildingID++) {
                                    if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                                        && DAT_BuildingsState.buildings[buildingID].owner
                                            == DAT_GameSynchronyState.currentPlayerSlotID
                                        && (DAT_BuildingsState.buildings[buildingID].buildingType
                                                == Map::Buildings::BT_WELL
                                            || DAT_BuildingsState.buildings[buildingID].buildingType
                                                == Map::Buildings::BT_WATERPOT)) {
                                        hasWell = true;
                                        break;
                                    }
                                }
                                if (!hasWell) {
                                    // "There are no wells in the castle my Liege. Should a fire break out we would be
                                    // in great danger."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 18),
                                        (char*)S_AP_CIVIL12_BIK_005AAAE8, (char*)S_GENERAL_MESSAGE3_WAV_005AA2C0);
                                }
                            }
                        }
                        for (_eventIndex = 0; _eventIndex < this->eventsCount; ++_eventIndex) {
                            if (DAT_GameState.mapAndTime.year < this->scenarioEvents[_eventIndex].header.year
                                || (DAT_GameState.mapAndTime.year == this->scenarioEvents[_eventIndex].header.year
                                    && DAT_GameState.mapAndTime.month < this->scenarioEvents[_eventIndex].header.month))
                                break;
                            if (this->scenarioEvents[_eventIndex].header.done != 0)
                                continue;
                            switch (this->scenarioEvents[_eventIndex].header.tl_type) {
                            case 3: {
                                int const scenarioEventType
                                    = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                if ((scenarioEventType == SET_WIN) || (scenarioEventType == SET_WIN_AND_MESSAGE)) {
                                    if (_previousScenarioEventIndex != -1) {
                                        this->scenarioEvents[_previousScenarioEventIndex].header.done = 1;
                                    }
                                    _previousScenarioEventIndex = _eventIndex;
                                }
                                int metConditionCount = 0;
                                int conditionCount = 0;
                                for (_subIndex = 0;
                                    _subIndex < countof(this->scenarioEvents[_eventIndex].data.scenario.conditions);
                                    ++_subIndex) {
                                    // an empty condition is skipped
                                    if (this->scenarioEvents[_eventIndex].data.scenario.conditions[_subIndex].enabled
                                        != 0) {
                                        conditionCount++;
                                        this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                        switch (_subIndex) {
                                        case 0:
                                            metConditionCount = conditionCount;
                                            break;
                                        case 1: {
                                            int const requiredPopulation = this->getDifficultyMultipliedValue(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            int const population
                                                = DAT_GameState
                                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                      .currentPopulation;
                                            if (population >= requiredPopulation) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 2: {
                                            int const killerID
                                                = DAT_GameState
                                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                      .lordKilledByPlayerID;
                                            if (!killerID)
                                                break;
                                            char const lord = this->scenarioEvents[_eventIndex]
                                                                  .data.scenario.conditions[_subIndex]
                                                                  .subType;
                                            // one || test in the if itself loses the match
                                            bool const killerMatches
                                                = lord == 0 || killerID == 10 || lord + 1 == killerID;
                                            if (killerMatches) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 3:
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .isEnemyLordKilled
                                                != 0) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        case 4: {
                                            int const requiredGold = this->getDifficultyMultipliedValue(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            int const gold
                                                = DAT_GameState
                                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                      .currentResources[Game::Resources::RT_GOLD];
                                            if (gold >= requiredGold) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 5: {
                                            int const requiredAmount = this->getDifficultyMultipliedValue(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            char const goodsType = this->scenarioEvents[_eventIndex]
                                                                       .data.scenario.conditions[_subIndex]
                                                                       .subType;
                                            bool met = false;
                                            if (goodsType == 0) {
                                                // no type given: any food counts
                                                static int const foods[]
                                                    = { Game::Resources::RT_BREAD, Game::Resources::RT_CHEESE,
                                                          Game::Resources::RT_MEAT, Game::Resources::RT_APPLE };
                                                int const player = DAT_GameSynchronyState.currentPlayerSlotID;
                                                int amount = 0;
                                                for (int food = 0; food < countof(foods); ++food) {
                                                    amount += DAT_GameState.playerDataArray[player]
                                                                  .currentResources[foods[food]];
                                                }
                                                if (amount >= requiredAmount) {
                                                    met = true;
                                                }
                                            } else {
                                                int resource = goodsType;
                                                if (resource == Game::Resources::RT_PARTIALPITCH) {
                                                    resource = Game::Resources::RT_PITCH;
                                                }
                                                if (DAT_GameState
                                                        .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                        .currentResources[resource]
                                                    >= requiredAmount) {
                                                    met = true;
                                                }
                                            }
                                            if (met) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 6:
                                        case 17: {
                                            int const requiredAmount = this->getDifficultyMultipliedValue(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            char const goodsType = this->scenarioEvents[_eventIndex]
                                                                       .data.scenario.conditions[_subIndex]
                                                                       .subType;
                                            bool met = false;
                                            if (goodsType == 0) {
                                                // no type given: any weapon or armor counts
                                                static int const weapons[] = { Game::Resources::RT_BOW,
                                                    Game::Resources::RT_CROSSBOW, Game::Resources::RT_SPEAR,
                                                    Game::Resources::RT_PIKE, Game::Resources::RT_MACE,
                                                    Game::Resources::RT_SWORD, Game::Resources::RT_LEATHERARMOR,
                                                    Game::Resources::RT_IRONARMOR };
                                                int const player = DAT_GameSynchronyState.currentPlayerSlotID;
                                                int amount = 0;
                                                for (int weapon = 0; weapon < countof(weapons); ++weapon) {
                                                    amount += DAT_GameState.playerDataArray[player]
                                                                  .currentResources[weapons[weapon]];
                                                }
                                                if (amount >= requiredAmount) {
                                                    met = true;
                                                }
                                            } else {
                                                int resource = goodsType;
                                                if (resource == Game::Resources::RT_PARTIALPITCH) {
                                                    resource = Game::Resources::RT_PITCH;
                                                }
                                                if (DAT_GameState
                                                        .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                        .currentResources[resource]
                                                    >= requiredAmount) {
                                                    met = true;
                                                }
                                            }
                                            if (met) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 7: {
                                            int const requiredAmount = this->getDifficultyMultipliedValue(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            char const goodsType = this->scenarioEvents[_eventIndex]
                                                                       .data.scenario.conditions[_subIndex]
                                                                       .subType;
                                            bool met = false;
                                            if (goodsType == 0) {
                                                // no type given: any of these counts. Foods, gold, flour, logs and
                                                // partial goods do not
                                                static int const goods[] = { Game::Resources::RT_ALE,
                                                    Game::Resources::RT_WOOD, Game::Resources::RT_HOPS,
                                                    Game::Resources::RT_STONE, Game::Resources::RT_IRON,
                                                    Game::Resources::RT_PITCH, Game::Resources::RT_WHEAT };
                                                int const player = DAT_GameSynchronyState.currentPlayerSlotID;
                                                int amount = 0;
                                                for (int good = 0; good < countof(goods); ++good) {
                                                    amount += DAT_GameState.playerDataArray[player]
                                                                  .currentResources[goods[good]];
                                                }
                                                if (amount >= requiredAmount) {
                                                    met = true;
                                                }
                                            } else {
                                                int resource = goodsType;
                                                if (resource == Game::Resources::RT_PARTIALPITCH) {
                                                    resource = Game::Resources::RT_PITCH;
                                                }
                                                if (DAT_GameState
                                                        .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                        .currentResources[resource]
                                                    >= requiredAmount) {
                                                    met = true;
                                                }
                                            }
                                            if (met) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 15:
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                == 0) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                                break;
                                            }
                                            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                                                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE
                                                && DAT_GameSynchronyState.currentPlayerSlotID == 1
                                                && DAT_TroopValueState.isAttackWaveComplete()) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        case 8: {
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                != 0)
                                                break;
                                            if (this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType
                                                    != SET_WIN_AND_MESSAGE
                                                && this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType
                                                    != SET_WIN
                                                && this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType
                                                    != SET_MISSION_SPECIAL) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                                break;
                                            }
                                            // an invasion that is still to come keeps this condition open
                                            bool laterInvasion = false;
                                            for (int laterEvent = _eventIndex + 1; laterEvent < this->eventsCount;
                                                laterEvent++) {
                                                if (this->scenarioEvents[laterEvent].header.tl_type == 1
                                                    && this->scenarioEvents[laterEvent].data.invasion.repeatMonths == 0
                                                    && this->scenarioEvents[laterEvent].header.done == 0) {
                                                    laterInvasion = true;
                                                    break;
                                                }
                                            }
                                            if (laterInvasion)
                                                break;
                                            this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                            metConditionCount++;
                                            break;
                                        }
                                        case 9:
                                            if (DAT_GameState.checkKeepEnclosed(
                                                    DAT_GameSynchronyState.currentPlayerSlotID)) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        case 10: {
                                            int livingWolves = 0;
                                            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                                                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        == Map::Units::UT_LIONSHWOLF) {
                                                    livingWolves++;
                                                }
                                            }
                                            if (livingWolves == 0) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 11:
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                != 0) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        case 12: {
                                            int troops = 0;
                                            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                                                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                                                    && DAT_UnitsState.units[unitID].owner
                                                        == DAT_GameSynchronyState.currentPlayerSlotID
                                                    && DAT_UnitsState.units[unitID].isStalked == 0
                                                    && DAT_UnitsState.units[unitID].isHidden == 0
                                                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_LADDER
                                                    && (DAT_UnitsState.units[unitID].unitType
                                                            != Map::Units::UT_E_ENGINEER
                                                        || DAT_UnitsState.units[unitID].resourceToDeposit != 0)
                                                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TOWER
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_BATTERINGRAM
                                                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_SHIELD
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_MANGONEL
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_BALLISTA
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_CATAPULT
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_FBALLISTA
                                                    && DAT_UnitsState.units[unitID].unitType
                                                        != Map::Units::UT_S_TREBUCHET) {
                                                    troops++;
                                                }
                                            }
                                            if (troops == 0) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 13: {
                                            char const side = this->scenarioEvents[_eventIndex]
                                                                  .data.scenario.conditions[_subIndex]
                                                                  .subType;
                                            if (side != 0) {
                                                if (((byte)(side - 1U) <= 3)
                                                    && (DAT_GameState.mapAndTime.hitsDealtToPlayerArray[side + 1]
                                                        >= (int)this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[_subIndex]
                                                            .value)) {
                                                    DAT_GameState.mapAndTime.hitsDealtToPlayerArray[side + 1] = 0;
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                    metConditionCount++;
                                                }
                                            } else {
                                                // Match-driven: without the pointer the compiler adds the slots up in
                                                // another order
                                                int const* const hits = DAT_GameState.mapAndTime.hitsDealtToPlayerArray;
                                                int total = 0;
                                                for (int slot = 0;
                                                    slot < countof(DAT_GameState.mapAndTime.hitsDealtToPlayerArray);
                                                    ++slot) {
                                                    total += hits[slot];
                                                }
                                                if (total >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value) {
                                                    for (int slot = 0;
                                                        slot < countof(DAT_GameState.mapAndTime.hitsDealtToPlayerArray);
                                                        ++slot) {
                                                        DAT_GameState.mapAndTime.hitsDealtToPlayerArray[slot] = 0;
                                                    }
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                    metConditionCount++;
                                                }
                                            }
                                            break;
                                        }
                                        case 14: {
                                            char const side = this->scenarioEvents[_eventIndex]
                                                                  .data.scenario.conditions[_subIndex]
                                                                  .subType;
                                            if (side != 0) {
                                                if (((byte)(side - 1U) <= 3)
                                                    && (DAT_GameState.mapAndTime.emenyHitArray[side + 1]
                                                        >= (int)this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[_subIndex]
                                                            .value)) {
                                                    DAT_GameState.mapAndTime.emenyHitArray[side + 1] = 0;
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                    metConditionCount++;
                                                }
                                            } else {
                                                int total = 0;
                                                for (int slot = 0;
                                                    slot < countof(DAT_GameState.mapAndTime.emenyHitArray); ++slot) {
                                                    total += DAT_GameState.mapAndTime.emenyHitArray[slot];
                                                }
                                                if (total >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value) {
                                                    for (int slot = 0;
                                                        slot < countof(DAT_GameState.mapAndTime.emenyHitArray);
                                                        ++slot) {
                                                        DAT_GameState.mapAndTime.emenyHitArray[slot] = 0;
                                                    }
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                    metConditionCount++;
                                                }
                                            }
                                            break;
                                        }
                                        case 20: {
                                            short const blessedPercentage
                                                = DAT_GameState
                                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                      .previousBlessedPeoplePercentage;
                                            short const requiredPercentage = this->scenarioEvents[_eventIndex]
                                                                                 .data.scenario.conditions[_subIndex]
                                                                                 .value;
                                            if (blessedPercentage >= requiredPercentage) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            }
                                            break;
                                        }
                                        case 22:
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .fearFactorLevel
                                                <= -(int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            }
                                            break;
                                        case 23: {
                                            int const requiredLevel = (int)this->scenarioEvents[_eventIndex]
                                                                          .data.scenario.conditions[_subIndex]
                                                                          .value;
                                            int const fearFactorLevel
                                                = DAT_GameState
                                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                      .fearFactorLevel;
                                            if (fearFactorLevel >= requiredLevel) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            }
                                            break;
                                        }
                                        case 21: {
                                            int const aleCoverage = DAT_GameState.computeAleCoverage(
                                                DAT_GameSynchronyState.currentPlayerSlotID);
                                            int const requiredCoverage = (int)this->scenarioEvents[_eventIndex]
                                                                             .data.scenario.conditions[_subIndex]
                                                                             .value;
                                            if (aleCoverage >= requiredCoverage) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            }
                                            break;
                                        }
                                        case 39:
                                            if (metConditionCount == conditionCount - 1) {
                                                UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                                    UI::Enums::DEID_TIME_UNTIL_VICTORY, 1);
                                                if (!this->SEC_Section1081) {
                                                    this->SEC_Section1080 = this->scenarioEvents[_eventIndex]
                                                                                .data.scenario.conditions[_subIndex]
                                                                                .value
                                                        * 800;
                                                    this->SEC_Section1090 = this->SEC_Section1080;
                                                }
                                                this->SEC_Section1081 = TRUE;
                                                if (this->SEC_Section1080 <= 0) {
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                    metConditionCount++;
                                                }
                                            } else {
                                                if (this->SEC_Section1081) {
                                                    UI::DisplayElements::
                                                        CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                                            UI::Enums::DEID_TIME_UNTIL_VICTORY, 0);
                                                }
                                                this->SEC_Section1081 = FALSE;
                                            }
                                            break;
                                        case 16:
                                            if (DAT_GameState.mapAndTime.wasCathedralDestroyed == 1) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            }
                                            break;
                                        case 18: {
                                            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP) {
                                                break;
                                            }
                                            int staffedFarms = 0;
                                            for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount;
                                                buildingID++) {
                                                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                                                    && DAT_BuildingsState.buildings[buildingID].buildingType
                                                        == Map::Buildings::BT_DAIRYFARM
                                                    && DAT_BuildingsState.buildings[buildingID]
                                                            .currentlyNeededEmployeeCount
                                                        == 0) {
                                                    staffedFarms++;
                                                }
                                            }
                                            if (staffedFarms >= SCGT_STAFFED_DAIRY_FARMS) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        case 19: {
                                            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP) {
                                                break;
                                            }
                                            int suppliedInns = 0;
                                            for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount;
                                                buildingID++) {
                                                if (DAT_BuildingsState.buildings[buildingID].logicalState != 0
                                                    && DAT_BuildingsState.buildings[buildingID].buildingType
                                                        == Map::Buildings::BT_INN
                                                    && DAT_BuildingsState.buildings[buildingID]
                                                            .currentlyNeededEmployeeCount
                                                        == 0
                                                    && DAT_BuildingsState.buildings[buildingID]
                                                            .flagonsOfAleOrCheeseOrReleaseDogs
                                                        > 0) {
                                                    suppliedInns++;
                                                }
                                            }
                                            if (suppliedInns >= SCGT_SUPPLIED_INNS) {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                metConditionCount++;
                                            } else {
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 0;
                                            }
                                            break;
                                        }
                                        }
                                    }
                                }
                                if (((this->scenarioEvents[_eventIndex].data.scenario.allOrAnyCondition != 0)
                                        || (!metConditionCount))
                                    && (metConditionCount < conditionCount))
                                    continue;
                                this->scenarioEvents[_eventIndex].header.done = 1;
                                DAT_GameState.mapAndTime.scenarioEventTimers[this->scenarioEvents[_eventIndex]
                                        .data.scenario.scenarioEventType] = 1;
                                switch (this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType) {
                                case SET_WIN_AND_MESSAGE:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        // a later win event that is due as well takes over from this one
                                        bool laterWinEvent = false;
                                        for (int laterEvent = _eventIndex + 1; laterEvent < this->eventsCount;
                                            laterEvent++) {
                                            if (this->scenarioEvents[laterEvent].header.tl_type == 3
                                                && (this->scenarioEvents[laterEvent].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[laterEvent].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[laterEvent].header.year
                                                    <= DAT_GameState.mapAndTime.year
                                                && (DAT_GameState.mapAndTime.year
                                                        != this->scenarioEvents[laterEvent].header.year
                                                    || DAT_GameState.mapAndTime.month
                                                        > this->scenarioEvents[laterEvent].header.month)) {
                                                laterWinEvent = true;
                                                break;
                                            }
                                        }
                                        if (laterWinEvent)
                                            break;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_WIN;
                                        this->scenarioEvents[_eventIndex].header.year = DAT_GameState.mapAndTime.year;
                                        int const nextMonth = DAT_GameState.mapAndTime.month + 1;
                                        this->scenarioEvents[_eventIndex].header.month = nextMonth;
                                        if (nextMonth >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = nextMonth - 12;
                                        }
                                    }
                                    break;
                                case SET_WIN:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        // a later win event that is due as well takes over from this one
                                        bool laterWinEvent = false;
                                        for (int laterEvent = _eventIndex + 1; laterEvent < this->eventsCount;
                                            laterEvent++) {
                                            if (this->scenarioEvents[laterEvent].header.tl_type == 3
                                                && (this->scenarioEvents[laterEvent].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[laterEvent].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[laterEvent].header.year
                                                    <= DAT_GameState.mapAndTime.year
                                                && (DAT_GameState.mapAndTime.year
                                                        != this->scenarioEvents[laterEvent].header.year
                                                    || DAT_GameState.mapAndTime.month
                                                        > this->scenarioEvents[laterEvent].header.month)) {
                                                laterWinEvent = true;
                                                break;
                                            }
                                        }
                                        if (laterWinEvent)
                                            break;
                                        if (((DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION)
                                                || (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1))
                                            || (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)) {
                                            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .gameEndState = 1;
                                            DAT_GameState.mapAndTime.gameEndCountdown = 240;
                                            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                                UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 1);
                                            if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                                || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab
                                                    = DAT_GameCore.tabTypeSiegeSubset;
                                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                                            }
                                            DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                                            if (0 < DAT_UnitsState.totalUnitsInSelection) {
                                                DAT_UnitsState.deselectAllUnitsOneByOne();
                                                DAT_UnitsState.queueEscapeCommand();
                                                DAT_MouseState.resetMouseCursorState();
                                            }
                                            this->field133_0x145d8 = 0;
                                            if (this->scenarioEvents[_eventIndex].data.scenario.conditions[1].enabled
                                                != 0) {
                                                this->field133_0x145d8 = 1;
                                            } else if (this->scenarioEvents[_eventIndex]
                                                           .data.scenario.conditions[4]
                                                           .enabled
                                                != 0) {
                                                this->field133_0x145d8 = 2;
                                            } else if (this->scenarioEvents[_eventIndex]
                                                           .data.scenario.conditions[5]
                                                           .enabled
                                                    == 0
                                                && this->scenarioEvents[_eventIndex].data.scenario.conditions[6].enabled
                                                    == 0
                                                && this->scenarioEvents[_eventIndex].data.scenario.conditions[7].enabled
                                                    == 0
                                                && this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[17]
                                                        .enabled
                                                    == 0) {
                                                this->field133_0x145d8 = 1;
                                            } else {
                                                this->field133_0x145d8 = 3;
                                            }
                                        }
                                    }
                                    break;
                                case SET_LOSE_AND_MESSAGE:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_LOSE;
                                        this->scenarioEvents[_eventIndex].header.year = DAT_GameState.mapAndTime.year;
                                        int const nextMonth = DAT_GameState.mapAndTime.month + 1;
                                        this->scenarioEvents[_eventIndex].header.month = nextMonth;
                                        if (nextMonth >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = nextMonth - 12;
                                        }
                                    }
                                    break;
                                case SET_LOSE:
                                    if ((DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .gameEndState
                                            == 0)
                                        && (((DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION
                                                 || (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1))
                                            || (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)))) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState = 2;
                                        DAT_UnitsState.holdBackAllAIPlayers();
                                        DAT_GameState.mapAndTime.gameEndCountdown = 240;
                                        if ((DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)
                                            && (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE)) {
                                            DAT_GameState.mapAndTime.gameEndCountdown = 640;
                                        }
                                        UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 2);
                                        if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                            || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                            DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab
                                                = DAT_GameCore.tabTypeSiegeSubset;
                                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                                        }
                                        DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                                        if (0 < DAT_UnitsState.totalUnitsInSelection) {
                                            DAT_UnitsState.deselectAllUnitsOneByOne();
                                            DAT_UnitsState.queueEscapeCommand();
                                            DAT_MouseState.resetMouseCursorState();
                                        }
                                    }
                                    break;
                                case SET_LION_SLEEPS:
                                    DAT_TribesState.flagTribesOfType(14);
                                    break;
                                case SET_LION_AWAKES: {
                                    int lionCount = this->scenarioEvents[_eventIndex].data.scenario.actionData;
                                    if (!lionCount) {
                                        lionCount = 1;
                                    }
                                    DAT_TribesState.consumeFlaggedTribesOfType(14, lionCount);
                                    break;
                                }
                                case SET_TRAVELING_FAIR: {
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        SEC_RNG.currentNumber2 % 9,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry],
                                        Map::Units::UT_JUGGLER);
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        (SEC_RNG.currentNumber2 >> 3) % 9,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry],
                                        Map::Units::UT_JUGGLER);
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        (SEC_RNG.currentNumber2 >> 6) % 9,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry],
                                        Map::Units::UT_JUGGLER);
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        (SEC_RNG.currentNumber2 >> 9) % 9,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry],
                                        Map::Units::UT_FIREEATER);
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        (SEC_RNG.currentNumber2 >> 0xc) % 9,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry],
                                        Map::Units::UT_FIREEATER);
                                    // "A 'Travelling Fair' has come to town, my Lord."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 1),
                                        DAT_MissionAestheticsDefinedData.RandomEvent1VideoName,
                                        (char*)S_RANDOM_EVENTS1_WAV_005AA8EC);
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_TIME_OFF:
                                    DAT_GameCore.isTimeHalted = TRUE;
                                    break;
                                case SET_TIME_ON:
                                    DAT_GameCore.isTimeHalted = FALSE;
                                    break;
                                case SET_CEDE_CASTLE: {
                                    DAT_GameState.switchPlayerOwnership(DAT_GameSynchronyState.currentPlayerSlotID);
                                    DAT_BuildingsState.setupBarracksCampgroundPositions(
                                        DAT_GameSynchronyState.currentPlayerSlotID);
                                    DAT_BuildingsState.setupMercenaryPostCampgroundPositions(
                                        DAT_GameSynchronyState.currentPlayerSlotID);
                                    DAT_UnitsState.triggerStoneTowerDeathForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID);
                                    DAT_BuildingsState.countPlayerResources(DAT_GameSynchronyState.currentPlayerSlotID);
                                    DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_HUNTERSHUT;
                                    DAT_GameCore.secondaryActiveMenuTabToSwitchTo.tabType
                                        = UI::Enums::BASMTT_HUNTERSHUT;
                                    DAT_GameCore.tabTypeSiegeSubset = UI::Enums::BMTT_CASTLE;
                                    if (((DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                            && ((DAT_GameCore.activeMenuTab.tabType != UI::Enums::BASMTT_STOCKS
                                                || (DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0),
                                                    DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU))))
                                        && ((DAT_GameCore.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                                            || (DAT_GameCore.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)))) {
                                        DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                            = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                                        DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                                    }
                                    int const playerID = DAT_GameSynchronyState.currentPlayerSlotID;
                                    int const lordID
                                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                              .lordID;
                                    if (lordID
                                        && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .lordUID
                                            != DAT_UnitsState.units[lordID].uid) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordID
                                            = 0;
                                        DAT_GameState.playerDataArray[playerID].lordUID = 0;
                                    }
                                    break;
                                }
                                case SET_CROSSBOW_AVAILABLE:
                                    DAT_GameCore.xbowProducible_logic = 1;
                                    break;
                                case SET_PLAGUE: {
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventPlagueCountdown = EVCD_PLAGUE;
                                    int const popularity
                                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                              .popularity;
                                    if (EVPL_POPULARITY_THRESHOLD < popularity) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity = (popularity - EVPL_POPULARITY_THRESHOLD) / EVPL_EXCESS_DIVISOR
                                            + EVPL_POPULARITY_THRESHOLD;
                                    }
                                    DAT_GameState.spawnPoisonCloudsAtRandomStorageOrArmyBuilding(
                                        DAT_GameSynchronyState.currentPlayerSlotID,
                                        this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    // "Plague has descended on our castle your lordship."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 2),
                                        DAT_MissionAestheticsDefinedData.RandomEvent2VideoName,
                                        (char*)S_RANDOM_EVENTS2_WAV_005AA888);
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_WHEAT_DISEASE: {
                                    int const hasFarm = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_WHEATFARM);
                                    if (hasFarm) {
                                        DAT_BuildingsState.harmWheatFarmsOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        // "A pestilence is devastating our wheat crops, Sire."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 3),
                                            DAT_MissionAestheticsDefinedData.RandomEvent3VideoName,
                                            (char*)S_RANDOM_EVENTS3_WAV_005AAAD4);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_HOPS_WEEVIL: {
                                    int const hasFarm = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_HOPFARM);
                                    if (hasFarm) {
                                        DAT_BuildingsState.harmHopFarmsOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        // "Our hops plants are overrun with hop weevil, the crop is ruined, My Liege."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 4),
                                            DAT_MissionAestheticsDefinedData.RandomEvent4VideoName,
                                            (char*)S_RANDOM_EVENTS4_WAV_005AAAC0);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_APPLE_BLIGHT: {
                                    int const hasFarm = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_APPLEFARM);
                                    if (hasFarm) {
                                        DAT_BuildingsState.harmAppleFarmTreesOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        // "Our apple orchards are barren, my lord. The people suspect witchcraft."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 5),
                                            (char*)S__005A5339, (char*)S_RANDOM_EVENTS5_WAV_005AAAAC);
                                        DAT_VideoBikQueue.playEventVideoBik((char*)S__005A5339,
                                            DAT_MissionAestheticsDefinedData.RandomEvent5VideoName, (char*)S__005A5339);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_TREE_FUNGUS: {
                                    DAT_LandscapeState.ageFourFifthsOfGrowingTrees();
                                    // "Sire, woodcutters report that the recent drought has killed off many trees."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 6),
                                        DAT_MissionAestheticsDefinedData.RandomEvent6VideoName,
                                        (char*)S_RANDOM_EVENTS6_WAV_005AA8C4);
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_RABBIT_EXPLOSION: {
                                    if (DAT_TribesState.hasAvailableSpawnSlotForWildlifeOrMercs()
                                        && (DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                                DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_HOPFARM)
                                            || DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                                DAT_GameSynchronyState.currentPlayerSlotID,
                                                Map::Buildings::BT_WHEATFARM))) {
                                        DAT_GameState.mapAndTime.eventCountdownRabbitInfestation
                                            = EVCD_RABBIT_INFESTATION;
                                        DAT_TribesState.spawnRabbitAtFirstFreeSpawnPoint();
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_TribesState.lastRabbitSpawnX, DAT_TribesState.lastRabbitSpawnY);
                                        // "Rabbits are breeding at an alarming rate Liege. Our crops are threatened."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 7),
                                            DAT_MissionAestheticsDefinedData.RandomEvent7VideoName,
                                            (char*)S_RANDOM_EVENTS7_WAV_005AA8D8);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_LION_ATTACK: {
                                    uint spawnY;
                                    uint spawnX;
                                    if (DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY)
                                        && DAT_ViewportRenderState.xyAreValid(spawnX, spawnY)) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .eventLionsCountdown = EVCD_LIONS;
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .popularity
                                            > EVPL_POPULARITY_THRESHOLD) {
                                            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .popularity
                                                = (DAT_GameState
                                                          .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                          .popularity
                                                      - EVPL_POPULARITY_THRESHOLD)
                                                    / EVPL_EXCESS_DIVISOR
                                                + EVPL_POPULARITY_THRESHOLD;
                                        }
                                        for (int lionIndex = 0;
                                            lionIndex < this->scenarioEvents[_eventIndex].data.scenario.actionData;
                                            lionIndex++) {
                                            DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY);
                                            dword const lionTribeID
                                                = DAT_TribesState.createAnimal(Map::M_MAPPER_LION, spawnX, spawnY,
                                                    DAT_TileMapState.HeightLayer
                                                        [DAT_ViewportRenderState.translationMatrix[spawnY].addXgetTile
                                                            + spawnX]);
                                            DAT_MinimapViewState.setSpawnMoment(spawnX, spawnY);
                                            DAT_TribesState.tribes[lionTribeID].unknownBool02 = 0;
                                            DAT_TribesState.tribes[lionTribeID].isEnraged = 1;
                                        }
                                        // "I have alarming reports that lions are abroad in the land.
                                        // People are scared my Lord."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 8),
                                            (char*)S__005A5339, (char*)S__005A5339);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_BANDITS: {
                                    if (DAT_GameState.hasAnySignpost()) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .eventBanditsCountdown = EVCD_BANDITS;
                                        DAT_TroopValueState.attackInfo.inv_count++;
                                        if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
                                            DAT_TroopValueState.attackInfo.inv_count = 1;
                                        }
                                        DAT_TroopValueState.initializeAttackWaveSlot(
                                            DAT_TroopValueState.attackInfo.inv_count, 0);
                                        DAT_TroopValueState.attackInfo
                                            .attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count] = 8;
                                        int const signpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
                                        dword const banditTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_MACEMEN,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y, 8,
                                            Map::Units::UT_E_MACE,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData + 1);
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y);
                                        for (int memberIndex = 0;
                                            memberIndex < DAT_TribesState.tribes[banditTribeID].size; ++memberIndex) {
                                            int const unitID
                                                = DAT_TribesState.getUnitIDForIndexInTribe(banditTribeID, memberIndex);
                                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 5;
                                            DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_NORMAL;
                                        }
                                        // "Bandits are operating near the castle Lordship."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 9),
                                            DAT_MissionAestheticsDefinedData.RandomEvent9VideoName,
                                            (char*)S_RANDOM_EVENTS9_WAV_005AA860);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_MAD_COWS: {
                                    int const hasFarm = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_DAIRYFARM);
                                    if (hasFarm) {
                                        DAT_UnitsState.setRandomNumberOnCows(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        DAT_BuildingsState.setDairyFarmCheeseCounter(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        // "Our cows have been struck down by a strange malady, my lord."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 10),
                                            (char*)S__005A5339, (char*)S_RANDOM_EVENTS10_WAV_005AAA98);
                                        DAT_VideoBikQueue.playEventVideoBik((char*)S__005A5339,
                                            DAT_MissionAestheticsDefinedData.RandomEvent10VideoName,
                                            (char*)S__005A5339);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_ARCHERS: {
                                    if (DAT_GameState.hasAnySignpost()) {
                                        int const signpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
                                        dword const archerTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_ARCHERS,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y,
                                            DAT_GameSynchronyState.currentPlayerSlotID, Map::Units::UT_E_ARCHER,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        dword const monkTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y,
                                            DAT_GameSynchronyState.currentPlayerSlotID, Map::Units::UT_E_MONK, 1);
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y);
                                        DAT_TribesState.tribes[archerTribeID].pendingScatterMove = 0;
                                        DAT_TribesState.tribes[monkTribeID].pendingScatterMove = 0;
                                        for (int archerIndex = 0;
                                            archerIndex < DAT_TribesState.tribes[archerTribeID].size; ++archerIndex) {
                                            int const unitID
                                                = DAT_TribesState.getUnitIDForIndexInTribe(archerTribeID, archerIndex);
                                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 8;
                                            DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_NORMAL;
                                        }
                                        for (int monkIndex = 0; monkIndex < DAT_TribesState.tribes[monkTribeID].size;
                                            monkIndex++) {
                                            int const unitID
                                                = DAT_TribesState.getUnitIDForIndexInTribe(monkTribeID, monkIndex);
                                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 8;
                                            DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_NORMAL;
                                        }
                                        int const keepID
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .id;
                                        if (0 < keepID) {
                                            BuildingTypeShort eventBuildingType
                                                = DAT_BuildingsState.buildings[keepID].buildingType;
                                            int targetX = 0;
                                            int targetY = 0;
                                            if (eventBuildingType == Map::Buildings::BT_MANORHOUSE) {
                                                targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                                                targetY = DAT_BuildingsState.buildings[keepID].y + 8;
                                            } else if (eventBuildingType == Map::Buildings::BT_STONEKEEP) {
                                                targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                                                targetY = DAT_BuildingsState.buildings[keepID].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_STRONGHOLD) {
                                                targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                                                targetY = DAT_BuildingsState.buildings[keepID].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFOUR) {
                                                targetX = DAT_BuildingsState.buildings[keepID].x + 4;
                                                targetY = DAT_BuildingsState.buildings[keepID].y + 4;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFIVE) {
                                                targetX = DAT_BuildingsState.buildings[keepID].x + 5;
                                                targetY = DAT_BuildingsState.buildings[keepID].y + 5;
                                            }
                                            DAT_TribesState.giveTribeMoveInstruction(archerTribeID, targetX, targetY, 0,
                                                0, Map::Units::Instructions::UMSE_0);
                                            DAT_TribesState.giveTribeMoveInstruction(
                                                monkTribeID, targetX, targetY, 0, 0, Map::Units::Instructions::UMSE_0);
                                        }
                                        // "Some outlaws from the woods have returned to our cause, my lord."
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 11),
                                            DAT_MissionAestheticsDefinedData.RandomEvent11VideoName,
                                            (char*)S_RANDOM_EVENTS11_WAV_005AA84C);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_MARRIAGE:
                                    DAT_GameState.mapAndTime.isLadyEnabled = 1;
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventMarriageCountdown = EVCD_MARRIAGE;
                                    if (10000
                                        < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity = 10000;
                                    }
                                    // "The people rejoice at your forthcoming marriage, Sire."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 12),
                                        DAT_MissionAestheticsDefinedData.RandomEvent12VideoName,
                                        (char*)S_RANDOM_EVENTS12_WAV_005AA8B0);
                                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_CHAPEL_BELL);
                                    break;
                                case SET_JESTER:
                                    DAT_GameState.mapAndTime.isJesterEnabled = 1;
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventJesterCountdown = EVCD_JESTER;
                                    if (10000
                                        < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity = 10000;
                                    }
                                    // "A Jester has arrived at the castle Liege. I have taken the liberty of offering
                                    // him employment."
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 13),
                                        DAT_MissionAestheticsDefinedData.RandomEvent13VideoName,
                                        (char*)S_RANDOM_EVENTS13_WAV_005AA89C);
                                    break;
                                case SET_THEFT_FROM_GRANARY: {
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .totalFood
                                        != 0) {
                                        DAT_BuildingsState.applyFoodLossPercentageToPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        // "Thieves have stolen some food from our granary."
                                        if (this->scenarioEvents[_eventIndex].data.scenario.actionData == 100) {
                                            DAT_VideoBikQueue.playEventVideoBik(
                                                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                    DE::SHCDE::TEXT_ACTION, 16),
                                                DAT_MissionAestheticsDefinedData.RandomEvent14VideoName,
                                                (char*)S_GENERAL_MESSAGE3_WAV_005AA2C0);
                                        } else {
                                            DAT_VideoBikQueue.playEventVideoBik(
                                                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                    DE::SHCDE::TEXT_ACTION, 14),
                                                DAT_MissionAestheticsDefinedData.RandomEvent14VideoName,
                                                (char*)S_GENERAL_MESSAGE3_WAV_005AA2C0);
                                        }
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_FIRE: {
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventFireCountdown = EVCD_FIRE;
                                    DAT_BuildingsState.spreadFireRandomlyToBuildings(
                                        DAT_GameSynchronyState.currentPlayerSlotID,
                                        this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    // "There is fire in the castle and we have not built any wells my Liege!"
                                    if (DAT_BuildingsState.findFirstBuildingOfType(
                                            DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_WELL)) {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            (char*)S_GENERAL_WARNING16_WAV_005AAA80);
                                    } else if (DAT_BuildingsState.findFirstBuildingOfType(
                                                   DAT_GameSynchronyState.currentPlayerSlotID,
                                                   Map::Buildings::BT_WATERPOT)) {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            (char*)S_GENERAL_WARNING16_WAV_005AAA80);
                                    } else {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 17),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            (char*)S_GENERAL_WARNING16_WAV_005AAA80);
                                    }
                                    byte const repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if (!repeatInterval)
                                        break;
                                    byte const repeatCount
                                        = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths;
                                    if (repeatCount == 1)
                                        break;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    int repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month + repeatDelay % 12;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                        this->scenarioEvents[_eventIndex].header.year++;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_MISSION_SPECIAL:
                                    if (((DAT_GameCore.gameMode_2 != Game::GM_CAMPAIGN_MISSION)
                                            && (this->scenarioEvents[_eventIndex].header.year == 1085))
                                        && (this->scenarioEvents[_eventIndex].header.month == 11)) {
                                        int memberIndex = 0;
                                        dword const archerTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_ARCHERS, 133, 278,
                                            DAT_GameSynchronyState.currentPlayerSlotID, Map::Units::UT_E_ARCHER, 20);
                                        DAT_TribesState.tribes[archerTribeID].pendingScatterMove = 3;
                                        while (memberIndex < DAT_TribesState.tribes[archerTribeID].size) {
                                            int const unitID = DAT_TribesState.getUnitIDForIndexInTribe(
                                                archerTribeID, memberIndex++);
                                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 6;
                                        }
                                    }
                                    break;
                                case SET_AUTO_BINKS_OFF:
                                    DAT_GameCore.section1076 = 1;
                                    break;
                                case SET_AUTO_BINKS_ON:
                                    DAT_GameCore.section1076 = 0;
                                    break;
                                case SET_TURN_OFF_REPEATING_INVASIONS:
                                    for (int invasion = 0; invasion < this->eventsCount; ++invasion) {
                                        if (this->scenarioEvents[invasion].header.tl_type == 1
                                            && this->scenarioEvents[invasion].data.invasion.repeatMonths != 0) {
                                            this->scenarioEvents[invasion].data.invasion.repeatMonths = 0;
                                            this->scenarioEvents[invasion].header.done = 1;
                                            this->scenarioEvents[invasion].header.year = 1181;
                                        }
                                    }
                                    break;
                                }
                                this->sortEventsByDate();
                                break;
                            }
                            case 2:
                                this->scenarioEvents[_eventIndex].header.done = 1;
                                break;
                            case 1: {
                                // invasion
                                DAT_GameState.mapAndTime.isInvasionImminent = 0;
                                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .aiHoldBackTicks = -200;
                                if (invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian]
                                    == -1) {
                                    DAT_TroopValueState.attackInfo.inv_count++;
                                    if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
                                        DAT_TroopValueState.attackInfo.inv_count = 1;
                                    }
                                    DAT_TroopValueState.initializeAttackWaveSlot(
                                        DAT_TroopValueState.attackInfo.inv_count,
                                        this->scenarioEvents[_eventIndex].data.invasion.messageMonth);
                                    invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian]
                                        = DAT_TroopValueState.attackInfo.inv_count;
                                    savedInvasionCount = DAT_TroopValueState.attackInfo.inv_count;
                                } else {
                                    DAT_TroopValueState.attackInfo.inv_count
                                        = invasionWaveSlot[this->scenarioEvents[_eventIndex]
                                                .data.invasion.crusaderArabian];
                                }
                                DAT_TroopValueState.attackInfo
                                    .attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count]
                                    = (char)this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian + 2;
                                for (_subIndex = 0; _subIndex < 25; ++_subIndex) {
                                    // unit types with a count of 0 are skipped
                                    int const unitCount = this->scenarioEvents[_eventIndex]
                                                              .data.invasion.unitCountsPerUnitType[_subIndex];
                                    if (!unitCount)
                                        continue;
                                    int _unitAIBehaviourTypeUnk = 0;
                                    UnitTypeInt _unitType = (UnitType)0;
                                    int _unitSpawnTotalAdjustment = 0;
                                    switch (_subIndex) {
                                    case 0:
                                        _unitAIBehaviourTypeUnk = 3;
                                        _unitType = Map::Units::UT_E_ARCHER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 1:
                                        _unitAIBehaviourTypeUnk = 7;
                                        _unitType = Map::Units::UT_E_XBOW;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 2:
                                        _unitAIBehaviourTypeUnk = 5;
                                        _unitType = Map::Units::UT_E_SPEAR;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 3:
                                        _unitAIBehaviourTypeUnk = 6;
                                        _unitType = Map::Units::UT_E_PIKE;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 4:
                                        _unitAIBehaviourTypeUnk = 9;
                                        _unitType = Map::Units::UT_E_MACE;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 5:
                                        _unitAIBehaviourTypeUnk = 8;
                                        _unitType = Map::Units::UT_E_SWORD;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 6:
                                        _unitAIBehaviourTypeUnk = 10;
                                        _unitType = Map::Units::UT_E_KNIGHT;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 7:
                                        _unitAIBehaviourTypeUnk = 4;
                                        _unitType = Map::Units::UT_E_LADDER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 8:
                                        _unitAIBehaviourTypeUnk = 11;
                                        _unitType = Map::Units::UT_E_ENGINEER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 9:
                                        _unitAIBehaviourTypeUnk = 22;
                                        _unitType = Map::Units::UT_S_CATAPULT;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 10:
                                        _unitAIBehaviourTypeUnk = 23;
                                        _unitType = Map::Units::UT_S_TREBUCHET;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 11:
                                        _unitAIBehaviourTypeUnk = 19;
                                        _unitType = Map::Units::UT_S_BATTERINGRAM;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 12:
                                        _unitAIBehaviourTypeUnk = 20;
                                        _unitType = Map::Units::UT_S_TOWER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 13:
                                        _unitAIBehaviourTypeUnk = 21;
                                        _unitType = Map::Units::UT_S_SHIELD;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 14:
                                        _unitAIBehaviourTypeUnk = 12;
                                        _unitType = Map::Units::UT_E_MONK;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 15:
                                        _unitAIBehaviourTypeUnk = 2;
                                        _unitType = Map::Units::UT_TUNNELER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 16:
                                        _unitAIBehaviourTypeUnk = 25;
                                        _unitType = Map::Units::UT_A_ARCHER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 17:
                                        _unitAIBehaviourTypeUnk = 26;
                                        _unitType = Map::Units::UT_A_SLAVE;
                                        _unitSpawnTotalAdjustment = IVGS_SLAVE;
                                        break;
                                    case 18:
                                        _unitAIBehaviourTypeUnk = 27;
                                        _unitType = Map::Units::UT_A_SLINGER;
                                        _unitSpawnTotalAdjustment = IVGS_SLINGER;
                                        break;
                                    case 19:
                                        _unitAIBehaviourTypeUnk = 28;
                                        _unitType = Map::Units::UT_A_ASSASSIN;
                                        _unitSpawnTotalAdjustment = IVGS_ASSASSIN;
                                        break;
                                    case 20:
                                        _unitAIBehaviourTypeUnk = 29;
                                        _unitType = Map::Units::UT_A_HARCHER;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    case 21:
                                        _unitAIBehaviourTypeUnk = 30;
                                        _unitType = Map::Units::UT_A_SWORDSMAN;
                                        _unitSpawnTotalAdjustment = IVGS_ARABIAN_SWORDSMAN;
                                        break;
                                    case 22:
                                        _unitAIBehaviourTypeUnk = 31;
                                        _unitType = Map::Units::UT_A_FIRETHROWER;
                                        _unitSpawnTotalAdjustment = IVGS_FIRETHROWER;
                                        break;
                                    case 23:
                                        _unitAIBehaviourTypeUnk = 24;
                                        _unitType = Map::Units::UT_S_FBALLISTA;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        break;
                                    }

                                    int _invasionAmplifier = IVDP_NORMAL;
                                    switch (DAT_GameState.mapAndTime.difficulty) {
                                    case 0:
                                        _invasionAmplifier = IVDP_EASY;
                                        break;
                                    case 2:
                                        _invasionAmplifier = IVDP_HARD;
                                        break;
                                    case 3:
                                        _invasionAmplifier = IVDP_VERY_HARD;
                                        break;
                                    }
                                    int _amplifiedUnitTotalForUnitType = (_invasionAmplifier * unitCount) / 100;
                                    char const siegeEngineCount = (char)_amplifiedUnitTotalForUnitType;
                                    if (_unitAIBehaviourTypeUnk == 22) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [0]
                                            + siegeEngineCount;
                                    } else if (_unitAIBehaviourTypeUnk == 23) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [1]
                                            + siegeEngineCount;
                                    } else if (_unitAIBehaviourTypeUnk == 19) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [2]
                                            + siegeEngineCount;
                                    } else if (_unitAIBehaviourTypeUnk == 20) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [3]
                                            + siegeEngineCount;
                                    } else if (_unitAIBehaviourTypeUnk == 21) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [4]
                                            + siegeEngineCount;
                                    } else if (_unitAIBehaviourTypeUnk == 24) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [8]
                                            + siegeEngineCount;
                                    } else {
                                        int _spawnUnitCount = _amplifiedUnitTotalForUnitType
                                            / (_amplifiedUnitTotalForUnitType / _unitSpawnTotalAdjustment + 1);
                                        while (0 < _amplifiedUnitTotalForUnitType) {
                                            if (_spawnUnitCount > _amplifiedUnitTotalForUnitType) {
                                                _spawnUnitCount = _amplifiedUnitTotalForUnitType;
                                            }
                                            int const side
                                                = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                            int const tribeIndex = invasionTribeCount[side];
                                            invasionTribeCount[side] = tribeIndex + 1;
                                            DAT_TribesState.spawnUnitsIntoNewTribe(tribeIndex, _unitAIBehaviourTypeUnk,
                                                DAT_GameState.mapAndTime
                                                    .signpostsMapEdge[DAT_TroopValueState.attackInfo.attackWaveSignposts
                                                            [DAT_TroopValueState.attackInfo.inv_count]][signpostIndex]
                                                    .x,
                                                DAT_GameState.mapAndTime
                                                    .signpostsMapEdge[DAT_TroopValueState.attackInfo.attackWaveSignposts
                                                            [DAT_TroopValueState.attackInfo.inv_count]][signpostIndex]
                                                    .y,
                                                side + 2, (UnitType)_unitType, (UnitType)0, _spawnUnitCount, 0);
                                            signpostIndex++;
                                            _amplifiedUnitTotalForUnitType -= _spawnUnitCount;
                                            if (signpostIndex >= signpostCount) {
                                                signpostIndex = 0;
                                            }
                                        }
                                    }
                                }
                                int const signpost = DAT_TroopValueState.attackInfo
                                                         .attackWaveSignposts[DAT_TroopValueState.attackInfo.inv_count];
                                DAT_MinimapViewState.setSpawnMoment(
                                    DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                                    DAT_GameState.mapAndTime.signpostEntryData[signpost].y);
                                DAT_TroopValueState.attackInfo.inv_count = savedInvasionCount;
                                if (!DAT_GameCore.section1076) {
                                    int const _crusaderOrArabian
                                        = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                    if (invasionVideoPlayed[_crusaderOrArabian] == 0) {
                                        invasionVideoPlayed[_crusaderOrArabian] = 1;
                                        switch (_crusaderOrArabian) {
                                        case 0:
                                            DAT_VideoBikQueue.playEventVideoBik((char*)S__005A5339,
                                                (char*)S_SULTAN_NERVOUS_BIK_005A79D4,
                                                (char*)S_INFIDEL_ATTACK_WAV_005AA808);
                                            break;
                                        case 1:
                                            DAT_VideoBikQueue.playEventVideoBik((char*)S__005A5339,
                                                (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C,
                                                (char*)S_ARABIAN_ATTACK_WAV_005AA838);
                                            break;
                                        }
                                        if ((DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                            && ((DAT_GameCore.activeMenuTab.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                                                || (DAT_GameCore.activeMenuTab.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)))) {
                                            DAT_GameCore.swapBuildMenuTab();
                                            if (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER) {
                                                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU) {
                                                    DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                                        = UI::Enums::BASMTT_HUNTERSHUT;
                                                } else if (DAT_GameCore.currentMenuViewType
                                                    == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                                                    DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = 231;
                                                }
                                            }
                                            DAT_GameCore.switchToMenuView(
                                                (UI::Enums::MenuViewType)DAT_GameCore.currentMenuViewType, 0);
                                        }
                                    }
                                }
                                int _repeatMonths = this->scenarioEvents[_eventIndex].data.invasion.repeatMonths;
                                if (!_repeatMonths) {
                                    this->scenarioEvents[_eventIndex].header.done = 1;
                                } else {
                                    this->scenarioEvents[_eventIndex].header.year += _repeatMonths / 12;
                                    int const repeatYear = this->scenarioEvents[_eventIndex].header.year;
                                    this->scenarioEvents[_eventIndex].header.month += _repeatMonths % 12;
                                    int const repeatMonth = this->scenarioEvents[_eventIndex].header.month;
                                    this->scenarioEvents[_eventIndex].header.pre_done = 0;
                                    if (repeatMonth >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month = repeatMonth - 12;
                                        this->scenarioEvents[_eventIndex].header.year = repeatYear + 1;
                                    }
                                    this->sortEventsByDate();
                                    _eventIndex--;
                                }
                                break;
                            }
                            }
                        }
                        int warningYear = DAT_GameState.mapAndTime.year;
                        int warningMonth = DAT_GameState.mapAndTime.month + 3;
                        if (warningMonth >= 12) {
                            warningMonth -= 12;
                            warningYear++;
                        }
                        for (int player = 0; player < countof(invasionVideoPlayed); ++player) {
                            invasionVideoPlayed[player] = 0;
                        }
                        for (_eventIndex = 0; _eventIndex < this->eventsCount; ++_eventIndex) {
                            if (warningYear != this->scenarioEvents[_eventIndex].header.year
                                || warningMonth != this->scenarioEvents[_eventIndex].header.month
                                || this->scenarioEvents[_eventIndex].header.pre_done != 0) {
                                continue;
                            }
                            this->scenarioEvents[_eventIndex].header.pre_done = 1;
                            switch (this->scenarioEvents[_eventIndex].header.tl_type) {
                            case 1: {
                                DAT_GameState.mapAndTime.isInvasionImminent = 1;
                                if (DAT_GameCore.section1076 != 0) {
                                    continue;
                                }
                                int const side = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                if (invasionVideoPlayed[side] != 0) {
                                    continue;
                                }
                                int invasionSize = 0;
                                int numInGroup = side * 4 + 1;
                                for (int k = 0; k < 25; ++k) {
                                    invasionSize
                                        += this->scenarioEvents[_eventIndex].data.invasion.unitCountsPerUnitType[k];
                                }
                                if (invasionSize >= 25) {
                                    if (invasionSize < 75) {
                                        numInGroup++;
                                    } else if (invasionSize < 150) {
                                        numInGroup += 2;
                                    } else {
                                        numInGroup += 3;
                                    }
                                }
                                invasionVideoPlayed[side] = 1;
                                switch (side) {
                                case 0:
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                            DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        (char*)S_GOOD_ARAB_NERVOUS_BIK_005AAA68,
                                        (&DAT_MissionAestheticsDefinedData.field_0xec)[numInGroup]);
                                    break;
                                case 1:
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                            DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        (char*)S_GOOD_SOLDIER_NERVOUS_BIK_005AA81C,
                                        (&DAT_MissionAestheticsDefinedData.field_0xec)[numInGroup]);
                                    break;
                                }
                                break;
                            }
                            }
                        }
                        if ((DAT_GameState.gameTicksLoadBalancer == 151) && (DAT_GameState.mapAndTime.week == 3)) {
                            int nextMonthYear = DAT_GameState.mapAndTime.year;
                            int nextMonth = DAT_GameState.mapAndTime.month + 1;
                            if (nextMonth >= 12) {
                                nextMonth -= 12;
                                nextMonthYear++;
                            }
                            for (int event = 0; event < this->eventsCount; ++event) {
                                if (nextMonthYear == this->scenarioEvents[event].header.year
                                    && nextMonth == this->scenarioEvents[event].header.month) {
                                    switch (this->scenarioEvents[event].header.tl_type) {
                                    case 1:
                                        DAT_GameState.mapAndTime.gameEventRelatedCountdown = 40;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

}
}
