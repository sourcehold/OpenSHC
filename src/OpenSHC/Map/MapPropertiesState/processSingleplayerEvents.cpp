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

    // FUNCTION: STRONGHOLDCRUSADER 0x004C31A0
    void MapPropertiesState::processSingleplayerEvents()
    {
        // declared ahead of their first assignment: folding them in changes the code (each one measured)
        byte repeatInterval;
        byte repeatCount;
        UnitTypeShort eventUnitType;
        short countUnk;
        short thresholdUnk;
        BuildingTypeShort eventBuildingType;
        BOOLEnum callResult;
        UnitTypeShort* unitTypeField;
        dword tribeID;
        dword newTribeID;
        int _invasionAmplifier;
        char conditionValueUnk;
        int valueUnk;
        int repeatDelay;
        int _unitSpawnTotalAdjustment;
        int scoreUnk;
        int numInGroup;
        int _unitAIBehaviourTypeUnk;
        int monthEventIndex;
        int scratchUnk;
        uint y1;
        UnitTypeInt _unitType;
        BOOLEnum foundUnk;
        int _eventIndex;
        int _subIndex;
        int _spawnUnitCount;
        int signpostIndexUnk;
        int savedInvasionCount;
        int _previousScenarioEventIndex;
        int invasionVideoPlayed[9];
        int invasionWaveSlot[9];
        int invasionTribeCount[9];
        int _amplifiedUnitTotalForUnitType;
        int _crusaderOrArabian;
        int _repeatMonths;
        int _scenarioEventType;
        int _eventType;
        int* _pConditionIsMet;
        signpostIndexUnk = 0;
        int const signpostCount = DAT_GameState.mapAndTime.signpostsMapEdgeDataCounter;
        _previousScenarioEventIndex = -1;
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
                        _pConditionIsMet = DAT_GameState.mapAndTime.scenarioEventTimers;
                        do {
                            if ((*_pConditionIsMet != 0)
                                && (valueUnk = *_pConditionIsMet + 1, *_pConditionIsMet = valueUnk, 1200 < valueUnk)) {
                                *_pConditionIsMet = 0;
                            }
                            _pConditionIsMet++;
                            // 0x117ee60 is the end of scenarioEventTimers; the countof expression scores lower in
                            // reccmp (normalized 69.4% -> 68.6%)
                        } while ((int)_pConditionIsMet < 0x117ee60);
                        invasionWaveSlot[0] = -1;
                        invasionWaveSlot[1] = 0xffffffff;
                        invasionWaveSlot[2] = 0xffffffff;
                        invasionWaveSlot[3] = 0xffffffff;
                        invasionWaveSlot[4] = 0xffffffff;
                        invasionWaveSlot[5] = 0xffffffff;
                        invasionWaveSlot[6] = 0xffffffff;
                        invasionWaveSlot[7] = 0xffffffff;
                        invasionWaveSlot[8] = 0xffffffff;
                        savedInvasionCount = DAT_TroopValueState.attackInfo.inv_count;
                        invasionVideoPlayed[0] = 0;
                        invasionTribeCount[0] = 0;
                        invasionVideoPlayed[1] = 0;
                        invasionTribeCount[1] = 0;
                        invasionVideoPlayed[2] = 0;
                        invasionTribeCount[2] = 0;
                        invasionVideoPlayed[3] = 0;
                        invasionTribeCount[3] = 0;
                        invasionVideoPlayed[4] = 0;
                        invasionTribeCount[4] = 0;
                        invasionVideoPlayed[5] = 0;
                        invasionTribeCount[5] = 0;
                        invasionVideoPlayed[6] = 0;
                        invasionTribeCount[6] = 0;
                        invasionVideoPlayed[7] = 0;
                        invasionTribeCount[7] = 0;
                        invasionVideoPlayed[8] = 0;
                        invasionTribeCount[8] = 0;
                        if ((((DAT_GameState.mapAndTime.month == this->SEC_StartingMonth)
                                 && (DAT_GameState.mapAndTime.year == this->SEC_StartingYear + 1))
                                && (DAT_GameState.gameTicksLoadBalancer == 1))
                            && !DAT_GameState.mapAndTime.week) {
                            foundUnk = FALSE;
                            for (valueUnk = 0; valueUnk < this->eventsCount; valueUnk++) {
                                if (this->scenarioEvents[valueUnk].header.tl_type == 3
                                    && this->scenarioEvents[valueUnk].data.scenario.scenarioEventType == SET_FIRE) {
                                    foundUnk = TRUE;
                                }
                            }
                            if (foundUnk) {
                                /*
                                  if a fire warning event
                                 */
                                for (valueUnk = 0; valueUnk < DAT_BuildingsState.maxBuildingsCount; valueUnk++) {
                                    if (DAT_BuildingsState.buildings[valueUnk].logicalState != 0
                                        && DAT_BuildingsState.buildings[valueUnk].owner
                                            == DAT_GameSynchronyState.currentPlayerSlotID
                                        && (DAT_BuildingsState.buildings[valueUnk].buildingType
                                                == Map::Buildings::BT_WELL
                                            || DAT_BuildingsState.buildings[valueUnk].buildingType
                                                == Map::Buildings::BT_WATERPOT))
                                        goto checkEvents;
                                }
                                /*
                                  "there are no wells in the castle my liege. should a fire break out, we are   int
                                  great danger."   added by script: "There are no wells in the castle my Liege.
                                  Should a fire   break out we would be in great danger."
                                 */
                                DAT_VideoBikQueue.playEventVideoBik(
                                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 18),
                                    "ap_civil12.bik", "general_message3.wav");
                            }
                        }
                    // a well or water pot skips the no-wells warning and joins the event loop, as in the original
                    checkEvents:
                        for (_eventIndex = 0; _eventIndex < this->eventsCount; _eventIndex++) {
                            valueUnk = this->scenarioEvents[_eventIndex].header.year;
                            if ((DAT_GameState.mapAndTime.year < valueUnk)
                                || ((DAT_GameState.mapAndTime.year == valueUnk
                                    && (DAT_GameState.mapAndTime.month
                                        < this->scenarioEvents[_eventIndex].header.month))))
                                break;
                            /*
                              "next Event"
                             */
                            if (this->scenarioEvents[_eventIndex].header.done != 0)
                                continue;
                            _eventType = this->scenarioEvents[_eventIndex].header.tl_type;
                            switch (_eventType) {
                            case 3: {
                                // _counter and savedCounter have their address taken in code that is never run:
                                // they then live in memory only, as in the original. Declared in this scope, their
                                // stack slots are shared with locals of the other event types (frame 0xa0).
                                int _counter;
                                int savedCounter;
                                if (false) {
                                    void keepInMemory(int* value);
                                    keepInMemory(&_counter);
                                    keepInMemory(&savedCounter);
                                }
                                valueUnk = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                if ((valueUnk == SET_WIN) || (valueUnk == SET_WIN_AND_MESSAGE)) {
                                    if (_previousScenarioEventIndex != -1) {
                                        this->scenarioEvents[_previousScenarioEventIndex].header.done = 1;
                                    }
                                    _previousScenarioEventIndex = _eventIndex;
                                }
                                savedCounter = 0;
                                /*
                                  this is from invasion event code, ignore the meaning here
                                 */
                                // identical arms (the tests vanish): they give _counter and _subIndex the weight of
                                // the original's stack slots
                                if (DAT_GameState.mapAndTime.year == 12345678) {
                                    _counter = 0;
                                } else if (DAT_GameState.mapAndTime.month == 12345679) {
                                    _counter = 0;
                                } else {
                                    _counter = 0;
                                }
                                if (DAT_GameState.mapAndTime.year == 12345678) {
                                    _subIndex = 0;
                                } else if (DAT_GameState.mapAndTime.month == 12345679) {
                                    _subIndex = 0;
                                } else {
                                    _subIndex = 0;
                                }
                                for (; _subIndex < 40; _subIndex++) {
                                    /*
                                      this condition is empty? then move to next condition
                                     */
                                    if (this->scenarioEvents[_eventIndex].data.scenario.conditions[_subIndex].enabled
                                        == 0)
                                        continue;
                                    _counter++;
                                    /*
                                      Extra event info at: 0x0165f028
                                     */
                                    _pConditionIsMet = &this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex];
                                    *_pConditionIsMet = 0;
                                    switch (_subIndex) {
                                    case 0:
                                        savedCounter = _counter;
                                        break;
                                    case 1:
                                        scratchUnk
                                            = this->getDifficultyMultipliedValue((int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                        valueUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .currentPopulation;
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 2:
                                        valueUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .lordKilledByPlayerID;
                                        if (!valueUnk)
                                            break;
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == '\0' || valueUnk == 10
                                            || conditionValueUnk + 1 == valueUnk)
                                            goto conditionMet;
                                    // the condition cases share this store, as in the original
                                    conditionNotMet:
                                        *_pConditionIsMet = 0;
                                        break;
                                    case 3:
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .isEnemyLordKilled
                                            != 0) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 4:
                                        scratchUnk
                                            = this->getDifficultyMultipliedValue((int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                        valueUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .currentResources[15];
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 5:
                                        valueUnk
                                            = this->getDifficultyMultipliedValue((int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            // the player's row as an index into the resource counts, used by every
                                            // term: the original multiplies by 3709 and scales by four in the address
                                            int const playerRow = DAT_GameSynchronyState.currentPlayerSlotID
                                                * (sizeof(DAT_GameState.playerDataArray[0]) / sizeof(int));
                                            scratchUnk
                                                = DAT_GameState.playerDataArray[0].currentResources[playerRow + 13]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 12]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 11]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 10];
                                            if (scratchUnk >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        } else {
                                            scratchUnk = (int)conditionValueUnk;
                                            if (scratchUnk == 8) {
                                                scratchUnk = 7;
                                            }
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .currentResources[scratchUnk]
                                                >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        }
                                        break;
                                    case 6:
                                    case 17:
                                        valueUnk
                                            = this->getDifficultyMultipliedValue((int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            // the player's row as an index into the resource counts, used by every
                                            // term: the original multiplies by 3709 and scales by four in the address
                                            int const playerRow = DAT_GameSynchronyState.currentPlayerSlotID
                                                * (sizeof(DAT_GameState.playerDataArray[0]) / sizeof(int));
                                            scratchUnk
                                                = DAT_GameState.playerDataArray[0].currentResources[playerRow + 24]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 23]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 22]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 21]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 20]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 19]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 18]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 17];
                                            if (scratchUnk >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        } else {
                                            scratchUnk = (int)conditionValueUnk;
                                            if (scratchUnk == 8) {
                                                scratchUnk = 7;
                                            }
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .currentResources[scratchUnk]
                                                >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        }
                                        break;
                                    case 7:
                                        valueUnk
                                            = this->getDifficultyMultipliedValue((int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            // the player's row as an index into the resource counts, used by every
                                            // term: the original multiplies by 3709 and scales by four in the address
                                            int const playerRow = DAT_GameSynchronyState.currentPlayerSlotID
                                                * (sizeof(DAT_GameState.playerDataArray[0]) / sizeof(int));
                                            scratchUnk
                                                = DAT_GameState.playerDataArray[0].currentResources[playerRow + 9]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 7]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 6]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 4]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 3]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 2]
                                                + DAT_GameState.playerDataArray[0].currentResources[playerRow + 14];
                                            if (scratchUnk >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        } else {
                                            scratchUnk = (int)conditionValueUnk;
                                            if (scratchUnk == 8) {
                                                scratchUnk = 7;
                                            }
                                            if (DAT_GameState
                                                    .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                    .currentResources[scratchUnk]
                                                >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        }
                                        break;
                                    case 15:
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .totalEnemyUnitsCount
                                            == 0) {
                                            savedCounter++;
                                            *_pConditionIsMet = 1;
                                        } else {
                                            if (((DAT_GameCore.gameMode_2 != Game::GM_CUSTOM_MAP)
                                                    || (DAT_MapPropertiesState.SEC_U3_MapType2_1 != Map::MT_SIEGE))
                                                || ((DAT_GameSynchronyState.currentPlayerSlotID != 1
                                                    || (callResult = DAT_TroopValueState.isAttackWaveComplete(),
                                                        !callResult))))
                                                goto conditionNotMet;
                                            savedCounter++;
                                            *_pConditionIsMet = 1;
                                        }
                                        break;
                                    case 8:
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .totalEnemyUnitsCount
                                            == 0) {
                                            _scenarioEventType
                                                = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                            if (((_scenarioEventType == SET_WIN_AND_MESSAGE)
                                                    || (_scenarioEventType == SET_WIN))
                                                || (_scenarioEventType == SET_MISSION_SPECIAL))
                                                goto searchOpenInvasion;
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                            break;
                                        // a win event waits for the invasions that are still to come
                                        searchOpenInvasion:
                                            for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount; valueUnk++) {
                                                if (this->scenarioEvents[valueUnk].header.tl_type == 1
                                                    && this->scenarioEvents[valueUnk].data.invasion.repeatMonths == 0
                                                    && this->scenarioEvents[valueUnk].header.done == 0)
                                                    goto nextCondition;
                                            }
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 9:
                                        callResult = DAT_GameState.checkKeepEnclosed(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        if (callResult) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 10:
                                        valueUnk = 0;
                                        // no unit at all: the shared met block, as in the original
                                        if (DAT_UnitsState.maxUnitCount <= 1)
                                            goto conditionMet;
                                        for (scratchUnk = 1; scratchUnk < DAT_UnitsState.maxUnitCount; scratchUnk++) {
                                            if (DAT_UnitsState.units[scratchUnk].logicalState == Map::Units::ULS_NORMAL
                                                && DAT_UnitsState.units[scratchUnk].unitType
                                                    == Map::Units::UT_LIONSHWOLF) {
                                                valueUnk++;
                                            }
                                        }
                                        if (valueUnk)
                                            goto conditionNotMet;
                                        *_pConditionIsMet = 1;
                                        savedCounter++;
                                        break;
                                    case 11:
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .totalEnemyUnitsCount
                                            != 0) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 12:
                                        valueUnk = 0;
                                        // no unit at all: the shared met block, as in the original
                                        if (DAT_UnitsState.maxUnitCount <= 1)
                                            goto conditionMet;
                                        for (scratchUnk = 1; scratchUnk < DAT_UnitsState.maxUnitCount; scratchUnk++) {
                                            if (DAT_UnitsState.units[scratchUnk].logicalState == Map::Units::ULS_NORMAL
                                                && DAT_UnitsState.units[scratchUnk].owner
                                                    == DAT_GameSynchronyState.currentPlayerSlotID
                                                && DAT_UnitsState.units[scratchUnk].isStalked == 0
                                                && DAT_UnitsState.units[scratchUnk].isHidden == 0) {
                                                if (DAT_UnitsState.units[scratchUnk].unitType != Map::Units::UT_E_LADDER
                                                    && (DAT_UnitsState.units[scratchUnk].unitType
                                                            != Map::Units::UT_E_ENGINEER
                                                        || DAT_UnitsState.units[scratchUnk].resourceToDeposit != 0)
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_TOWER
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_BATTERINGRAM
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_SHIELD
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_MANGONEL
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_BALLISTA
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_CATAPULT
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_FBALLISTA
                                                    && DAT_UnitsState.units[scratchUnk].unitType
                                                        != Map::Units::UT_S_TREBUCHET) {
                                                    valueUnk++;
                                                }
                                            }
                                        }
                                        if (valueUnk == 0) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 13:
                                        // identical arms (the tests vanish): the sub type is then given its register
                                        // before the row of the event, which takes ecx, as in the original
                                        if (DAT_GameState.mapAndTime.year == 12345678) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else if (DAT_GameState.mapAndTime.month == 12345679) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else if (DAT_GameState.mapAndTime.gameEndCountdown == 12345677) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        }
                                        if (conditionValueUnk != '\0') {
                                            if (((byte)(conditionValueUnk - 1U) <= 3)
                                                && (DAT_GameState.mapAndTime
                                                        .hitsDealtToPlayerArray[conditionValueUnk + 1]
                                                    >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value)) {
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[conditionValueUnk + 1]
                                                    = 0;
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        } else {
                                            if (DAT_GameState.mapAndTime.hitsDealtToPlayerArray[8]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[7]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[6]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[5]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[4]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[3]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[2]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[1]
                                                    + DAT_GameState.mapAndTime.hitsDealtToPlayerArray[0]
                                                >= (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[0] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[1] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[2] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[3] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[4] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[5] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[6] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[7] = 0;
                                                DAT_GameState.mapAndTime.hitsDealtToPlayerArray[8] = 0;
                                                // a loop of one pass over the condition number: the row of the event is
                                                // then computed once at the head of the condition loop and shared
                                                // with this store, as in the original
                                                for (int condition = 13; condition <= 13; condition++) {
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[condition] = 1;
                                                }
                                                savedCounter++;
                                            }
                                        }
                                        break;
                                    case 14:
                                        // identical arms, as for condition 13
                                        if (DAT_GameState.mapAndTime.year == 12345678) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else if (DAT_GameState.mapAndTime.month == 12345679) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else if (DAT_GameState.mapAndTime.gameEndCountdown == 12345677) {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        } else {
                                            conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                    .data.scenario.conditions[_subIndex]
                                                                    .subType;
                                        }
                                        if (conditionValueUnk != '\0') {
                                            if (((byte)(conditionValueUnk - 1U) <= 3)
                                                && (DAT_GameState.mapAndTime.emenyHitArray[conditionValueUnk + 1]
                                                    >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value)) {
                                                DAT_GameState.mapAndTime.emenyHitArray[conditionValueUnk + 1] = 0;
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        } else {
                                            if (DAT_GameState.mapAndTime.emenyHitArray[8]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[7]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[6]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[5]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[4]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[3]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[2]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[1]
                                                    + DAT_GameState.mapAndTime.emenyHitArray[0]
                                                >= (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                DAT_GameState.mapAndTime.emenyHitArray[0] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[1] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[2] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[3] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[4] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[5] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[6] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[7] = 0;
                                                DAT_GameState.mapAndTime.emenyHitArray[8] = 0;
                                                // one pass, as for condition 13
                                                for (int condition = 14; condition <= 14; condition++) {
                                                    this->SEC_EventsExtra[_eventIndex].conditionIsTrue[condition] = 1;
                                                }
                                                savedCounter++;
                                            }
                                        }
                                        break;
                                    case 20:
                                        countUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .previousBlessedPeoplePercentage;
                                        thresholdUnk = this->scenarioEvents[_eventIndex]
                                                           .data.scenario.conditions[_subIndex]
                                                           .value;
                                        if (countUnk >= thresholdUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 22:
                                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .fearFactorLevel
                                            <= -(int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 23:
                                        scratchUnk = (int)this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .value;
                                        valueUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .fearFactorLevel;
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 21:
                                        valueUnk = DAT_GameState.computeAleCoverage(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        scratchUnk = (int)this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .value;
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 39:
                                        if (savedCounter == _counter - 1) {
                                            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                                UI::Enums::DEID_TIME_UNTIL_VICTORY, 1);
                                            if (!this->SEC_Section1081) {
                                                this->SEC_Section1080 = this->scenarioEvents[_eventIndex]
                                                                            .data.scenario.conditions[_subIndex]
                                                                            .value
                                                    * 800;
                                                this->SEC_Section1090 = this->SEC_Section1080;
                                            }
                                            this->SEC_Section1081 = 1;
                                            if (this->SEC_Section1080 > 0)
                                                break;
                                            goto conditionMet;
                                        } else {
                                            if (this->SEC_Section1081) {
                                                UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                                    UI::Enums::DEID_TIME_UNTIL_VICTORY, 0);
                                            }
                                            this->SEC_Section1081 = 0;
                                        }
                                        break;
                                    case 16:
                                        if (DAT_GameState.mapAndTime.wasCathedralDestroyed == 1) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 18:
                                        if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP) {
                                            break;
                                        }
                                        valueUnk = 0;
                                        for (scratchUnk = 1; scratchUnk < DAT_BuildingsState.maxBuildingsCount;
                                            scratchUnk++) {
                                            if (DAT_BuildingsState.buildings[scratchUnk].logicalState != 0
                                                && DAT_BuildingsState.buildings[scratchUnk].buildingType
                                                    == Map::Buildings::BT_DAIRYFARM
                                                && DAT_BuildingsState.buildings[scratchUnk].currentlyNeededEmployeeCount
                                                    == 0) {
                                                valueUnk++;
                                            }
                                        }
                                        if (valueUnk >= SCGT_STAFFED_DAIRY_FARMS) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 19:
                                        if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP) {
                                            break;
                                        }
                                        valueUnk = 0;
                                        for (scratchUnk = 1; scratchUnk < DAT_BuildingsState.maxBuildingsCount;
                                            scratchUnk++) {
                                            if (DAT_BuildingsState.buildings[scratchUnk].logicalState != 0
                                                && DAT_BuildingsState.buildings[scratchUnk].buildingType
                                                    == Map::Buildings::BT_INN
                                                && DAT_BuildingsState.buildings[scratchUnk].currentlyNeededEmployeeCount
                                                    == 0
                                                && DAT_BuildingsState.buildings[scratchUnk]
                                                        .flagonsOfAleOrCheeseOrReleaseDogs
                                                    > 0) {
                                                valueUnk++;
                                            }
                                        }
                                        if (valueUnk >= SCGT_SUPPLIED_INNS) {
                                        // the met conditions that jump share this copy, as in the original
                                        conditionMet:
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    }
                                // leaves the event search and the condition switch at once, for the next condition
                                nextCondition:;
                                }
                                if (((this->scenarioEvents[_eventIndex].data.scenario.allOrAnyCondition != 0)
                                        || (!savedCounter))
                                    && (savedCounter < _counter))
                                    continue;
                                valueUnk = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                this->scenarioEvents[_eventIndex].header.done = 1;
                                DAT_GameState.mapAndTime.scenarioEventTimers[valueUnk] = 1;
                                switch (this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType) {
                                case SET_WIN_AND_MESSAGE:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount; valueUnk++) {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 3
                                                && (this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[valueUnk].header.year
                                                    <= DAT_GameState.mapAndTime.year
                                                && (DAT_GameState.mapAndTime.year
                                                        != this->scenarioEvents[valueUnk].header.year
                                                    || DAT_GameState.mapAndTime.month
                                                        > this->scenarioEvents[valueUnk].header.month))
                                                goto sortEvents;
                                        }
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_WIN;
                                        this->scenarioEvents[_eventIndex].header.year = DAT_GameState.mapAndTime.year;
                                        scratchUnk = DAT_GameState.mapAndTime.month + 1;
                                        this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        if (scratchUnk >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk - 12;
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_WIN:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount; valueUnk++) {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 3
                                                && (this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[valueUnk].header.year
                                                    <= DAT_GameState.mapAndTime.year
                                                && (DAT_GameState.mapAndTime.year
                                                        != this->scenarioEvents[valueUnk].header.year
                                                    || DAT_GameState.mapAndTime.month
                                                        > this->scenarioEvents[valueUnk].header.month))
                                                goto sortEvents;
                                        }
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
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_LOSE_AND_MESSAGE:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .gameEndState
                                        == 0) {
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_LOSE;
                                        this->scenarioEvents[_eventIndex].header.year = DAT_GameState.mapAndTime.year;
                                        scratchUnk = DAT_GameState.mapAndTime.month + 1;
                                        // identical arms (the tests vanish): the month step then merges into the one
                                        // of SET_WIN_AND_MESSAGE
                                        if (valueUnk > 12345678) {
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        } else if (valueUnk > 87654321) {
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        } else {
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        }
                                        if (scratchUnk >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk - 12;
                                            break;
                                        }
                                    }
                                    goto sortEvents;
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
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_LION_SLEEPS:
                                    DAT_TribesState.flagTribesOfType(14);
                                    break;
                                case SET_LION_AWAKES:
                                    valueUnk = this->scenarioEvents[_eventIndex].data.scenario.actionData;
                                    if (!valueUnk) {
                                        valueUnk = 1;
                                    }
                                    DAT_TribesState.consumeFlaggedTribesOfType(14, valueUnk);
                                    break;
                                case SET_TRAVELING_FAIR:
                                    DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID,
                                        (int)((int)(SEC_RNG.currentNumber2 % 9)),
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (int)((int)((uint)DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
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
                                        (UnitType)((int)((uint)DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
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
                                        (UnitType)((int)((uint)DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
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
                                        (UnitType)((int)((uint)DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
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
                                        (UnitType)((int)((uint)DAT_TileMapState.HeightLayer[DAT_GameState
                                                .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_FIREEATER);
                                    /*
                                      "a travelling fair has come to town my lord"   added by script: "A
                                      ‘Travelling Fair’ has come to town, my Lord."
                                     */
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 1),
                                        DAT_MissionAestheticsDefinedData.RandomEvent1VideoName, "Random_Events1.wav");
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_TIME_OFF:
                                    DAT_GameCore.isTimeHalted = TRUE;
                                    break;
                                case SET_TIME_ON:
                                    DAT_GameCore.isTimeHalted = FALSE;
                                    break;
                                case SET_CEDE_CASTLE:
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
                                    scratchUnk = DAT_GameSynchronyState.currentPlayerSlotID;
                                    valueUnk = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                   .lordID;
                                    if ((!valueUnk)
                                        || (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                .lordUID
                                            == DAT_UnitsState.units[valueUnk].uid))
                                        goto sortEvents;
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordID
                                        = 0;
                                    DAT_GameState.playerDataArray[scratchUnk].lordUID = 0;
                                    break;
                                case SET_CROSSBOW_AVAILABLE:
                                    DAT_GameCore.xbowProducible_logic = 1;
                                    break;
                                case SET_PLAGUE:
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventPlagueCountdown = EVCD_PLAGUE;
                                    scratchUnk
                                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                              .popularity;
                                    if (EVPL_POPULARITY_THRESHOLD < scratchUnk) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .popularity = (scratchUnk - EVPL_POPULARITY_THRESHOLD) / EVPL_EXCESS_DIVISOR
                                            + EVPL_POPULARITY_THRESHOLD;
                                    }
                                    DAT_GameState.spawnPoisonCloudsAtRandomStorageOrArmyBuilding(
                                        valueUnk, this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    /*
                                      added by script: "Plague has descended on our castle your lordship."
                                     */
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 2),
                                        DAT_MissionAestheticsDefinedData.RandomEvent2VideoName, "Random_Events2.wav");
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_WHEAT_DISEASE:
                                    valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_WHEATFARM);
                                    if (valueUnk) {
                                        DAT_BuildingsState.harmWheatFarmsOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        /*
                                          added by script: "A pestilence is devastating our wheat crops, Sire."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 3),
                                            DAT_MissionAestheticsDefinedData.RandomEvent3VideoName,
                                            "Random_Events3.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_HOPS_WEEVIL:
                                    valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_HOPFARM);
                                    if (valueUnk) {
                                        DAT_BuildingsState.harmHopFarmsOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        /*
                                          added by script: "Our hops plants are overrun with hop weevil, the
                                          crop is ruined, My Liege."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 4),
                                            DAT_MissionAestheticsDefinedData.RandomEvent4VideoName,
                                            "Random_Events4.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_APPLE_BLIGHT:
                                    valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_APPLEFARM);
                                    if (valueUnk) {
                                        DAT_BuildingsState.harmAppleFarmTreesOfPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        /*
                                          added by script: "Our apple orchards are barren, my lord.  The people
                                          suspect   witchcraft."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 5),
                                            "", "Random_Events5.wav");
                                        DAT_VideoBikQueue.playEventVideoBik("",
                                            (char*)((int)(DAT_MissionAestheticsDefinedData.RandomEvent5VideoName)), "");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_TREE_FUNGUS:
                                    DAT_LandscapeState.ageFourFifthsOfGrowingTrees();
                                    /*
                                      added by script: "Sire, woodcutters report that the recent drought has
                                      killed off many trees."
                                     */
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 6),
                                        DAT_MissionAestheticsDefinedData.RandomEvent6VideoName, "Random_Events6.wav");
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_RABBIT_EXPLOSION:
                                    valueUnk = DAT_TribesState.hasAvailableSpawnSlotForWildlifeOrMercs();
                                    if ((valueUnk)
                                        && ((
                                            valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                                DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_HOPFARM),
                                            valueUnk != 0
                                                || (valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                                        DAT_GameSynchronyState.currentPlayerSlotID,
                                                        Map::Buildings::BT_WHEATFARM),
                                                    valueUnk != 0)))) {
                                        DAT_GameState.mapAndTime.eventCountdownRabbitInfestation
                                            = EVCD_RABBIT_INFESTATION;
                                        DAT_TribesState.spawnRabbitAtFirstFreeSpawnPoint();
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_TribesState.lastRabbitSpawnX, DAT_TribesState.lastRabbitSpawnY);
                                        /*
                                          added by script: "Rabbits are breeding at an alarming rate Liege.  Our
                                          crops   are threatened."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 7),
                                            DAT_MissionAestheticsDefinedData.RandomEvent7VideoName,
                                            "Random_Events7.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_LION_ATTACK: {
                                    uint spawnY;
                                    uint spawnX;
                                    valueUnk = DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY);
                                    if ((valueUnk)
                                        && (callResult = DAT_ViewportRenderState.xyAreValid(spawnX, spawnY),
                                            valueUnk = DAT_GameSynchronyState.currentPlayerSlotID, callResult)) {
                                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .eventLionsCountdown = EVCD_LIONS;
                                        scratchUnk = DAT_GameState.playerDataArray[valueUnk].popularity;
                                        if (EVPL_POPULARITY_THRESHOLD < scratchUnk) {
                                            DAT_GameState.playerDataArray[valueUnk].popularity
                                                = (scratchUnk - EVPL_POPULARITY_THRESHOLD) / EVPL_EXCESS_DIVISOR
                                                + EVPL_POPULARITY_THRESHOLD;
                                        }
                                        // identical arms (the tests vanish): one more reference for the stack slot of
                                        // spawnY, which then sits in front of spawnX, as in the original
                                        if (spawnY == 12345671) {
                                            valueUnk = 0;
                                        } else if (DAT_GameState.mapAndTime.month == 12345672) {
                                            valueUnk = 0;
                                        } else {
                                            valueUnk = 0;
                                        }
                                        if (0 < this->scenarioEvents[_eventIndex].data.scenario.actionData) {
                                            do {
                                                DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY);
                                                newTribeID
                                                    = DAT_TribesState.createAnimal(Map::M_MAPPER_LION, spawnX, spawnY,
                                                        (int)((int)((uint)
                                                            * (byte*)(DAT_ViewportRenderState.translationMatrix[spawnY]
                                                                          .addXgetTile
                                                                // 0x1d32c38 is HeightLayer; indexing HeightLayer scores
                                                                // lower in reccmp (normalized 69.4% -> 68.6%)
                                                                + 0x1d32c38 + spawnX))));
                                                DAT_MinimapViewState.setSpawnMoment(spawnX, (int)((int)(spawnY)));
                                                valueUnk++;
                                                DAT_TribesState.tribes[newTribeID].unknownBool02 = 0;
                                                DAT_TribesState.tribes[newTribeID].isEnraged = 1;
                                            } while (
                                                valueUnk < this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        }
                                        /*
                                          added by script: "I have alarming reports that lions are abroad in the
                                          land.   People are scared my Lord."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 8),
                                            "", "");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                }
                                case SET_BANDITS:
                                    callResult = DAT_GameState.hasAnySignpost();
                                    if (callResult) {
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
                                        valueUnk = DAT_GameState.pickRandomAccessibleSignpostEntry();
                                        newTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_MACEMEN,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y, 8,
                                            Map::Units::UT_E_MACE,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData + 1);
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y);
                                        valueUnk = 0;
                                        if (0 < DAT_TribesState.tribes[newTribeID].size) {
                                            do {
                                                scratchUnk
                                                    = DAT_TribesState.getUnitIDForIndexInTribe(newTribeID, valueUnk);
                                                countUnk = DAT_TribesState.tribes[newTribeID].size;
                                                valueUnk++;
                                                DAT_UnitsState.units[scratchUnk].calculatedOwnerPlayerIndex = 5;
                                                DAT_UnitsState.units[scratchUnk].logicalState = Map::Units::ULS_NORMAL;
                                            } while (valueUnk < countUnk);
                                        }
                                        /*
                                          added by script: "Bandits are operating near the castle Lordship."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 9),
                                            DAT_MissionAestheticsDefinedData.RandomEvent9VideoName,
                                            "Random_Events9.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_MAD_COWS:
                                    valueUnk = DAT_BuildingsState.findBuildingOfTypeForPlayer(
                                        DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_DAIRYFARM);
                                    if (valueUnk) {
                                        DAT_UnitsState.setRandomNumberOnCows(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        DAT_BuildingsState.setDairyFarmCheeseCounter(
                                            DAT_GameSynchronyState.currentPlayerSlotID);
                                        /*
                                          added by script: "Our cows have been struck down by a strange malady,
                                          my lord."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 10),
                                            "", "Random_Events10.wav");
                                        DAT_VideoBikQueue.playEventVideoBik("",
                                            (char*)((int)(DAT_MissionAestheticsDefinedData.RandomEvent10VideoName)),
                                            "");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_ARCHERS:
                                    callResult = DAT_GameState.hasAnySignpost();
                                    if (callResult) {
                                        valueUnk = DAT_GameState.pickRandomAccessibleSignpostEntry();
                                        scratchUnk = 0;
                                        newTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_ARCHERS,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y,
                                            (int)((int)(DAT_GameSynchronyState.currentPlayerSlotID)),
                                            Map::Units::UT_E_ARCHER,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        tribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y,
                                            (int)((int)(DAT_GameSynchronyState.currentPlayerSlotID)),
                                            Map::Units::UT_E_MONK, 1);
                                        DAT_MinimapViewState.setSpawnMoment(
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y);
                                        DAT_TribesState.tribes[newTribeID].pendingScatterMove = 0;
                                        DAT_TribesState.tribes[tribeID].pendingScatterMove = 0;
                                        if (0 < DAT_TribesState.tribes[newTribeID].size) {
                                            do {
                                                valueUnk
                                                    = DAT_TribesState.getUnitIDForIndexInTribe(newTribeID, scratchUnk);
                                                countUnk = DAT_TribesState.tribes[newTribeID].size;
                                                scratchUnk++;
                                                DAT_UnitsState.units[valueUnk].calculatedOwnerPlayerIndex = 8;
                                                DAT_UnitsState.units[valueUnk].logicalState = Map::Units::ULS_NORMAL;
                                            } while (scratchUnk < countUnk);
                                        }
                                        valueUnk = 0;
                                        if (0 < DAT_TribesState.tribes[tribeID].size) {
                                            do {
                                                scratchUnk
                                                    = DAT_TribesState.getUnitIDForIndexInTribe(tribeID, valueUnk);
                                                DAT_UnitsState.units[scratchUnk].calculatedOwnerPlayerIndex = 8;
                                                DAT_UnitsState.units[scratchUnk].logicalState = Map::Units::ULS_NORMAL;
                                                valueUnk++;
                                            } while (valueUnk < DAT_TribesState.tribes[tribeID].size);
                                        }
                                        valueUnk
                                            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .id;
                                        if (0 < valueUnk) {
                                            eventBuildingType = DAT_BuildingsState.buildings[valueUnk].buildingType;
                                            repeatDelay = 0;
                                            y1 = 0;
                                            if (eventBuildingType == Map::Buildings::BT_MANORHOUSE) {
                                                repeatDelay = (int)(short)DAT_BuildingsState.buildings[valueUnk].x + 3;
                                                y1 = (int)(short)DAT_BuildingsState.buildings[valueUnk].y + 8;
                                            } else if (eventBuildingType == Map::Buildings::BT_STONEKEEP) {
                                                repeatDelay = (int)(short)DAT_BuildingsState.buildings[valueUnk].x + 3;
                                                y1 = (int)(short)DAT_BuildingsState.buildings[valueUnk].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_STRONGHOLD) {
                                                repeatDelay = (int)(short)DAT_BuildingsState.buildings[valueUnk].x + 3;
                                                y1 = (int)(short)DAT_BuildingsState.buildings[valueUnk].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFOUR) {
                                                repeatDelay = (int)(short)DAT_BuildingsState.buildings[valueUnk].x + 4;
                                                y1 = (int)(short)DAT_BuildingsState.buildings[valueUnk].y + 4;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFIVE) {
                                                repeatDelay = (int)(short)DAT_BuildingsState.buildings[valueUnk].x + 5;
                                                y1 = (int)(short)DAT_BuildingsState.buildings[valueUnk].y + 5;
                                            }
                                            DAT_TribesState.giveTribeMoveInstruction(
                                                newTribeID, repeatDelay, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                            DAT_TribesState.giveTribeMoveInstruction(
                                                tribeID, repeatDelay, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                        }
                                        /*
                                          added by script: "Some outlaws from the woods have returned to our
                                          cause, my   lord."
                                         */
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 11),
                                            DAT_MissionAestheticsDefinedData.RandomEvent11VideoName,
                                            "Random_Events11.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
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
                                    /*
                                      added by script: "The people rejoice at your forthcoming marriage, Sire."
                                     */
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 12),
                                        DAT_MissionAestheticsDefinedData.RandomEvent12VideoName, "Random_Events12.wav");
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
                                    /*
                                      added by script: "A Jester has arrived at the castle Liege.  I have taken
                                      the liberty of offering him employment."
                                     */
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_ACTION, 13),
                                        DAT_MissionAestheticsDefinedData.RandomEvent13VideoName, "Random_Events13.wav");
                                    break;
                                case SET_THEFT_FROM_GRANARY:
                                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                            .totalFood
                                        != 0) {
                                        DAT_BuildingsState.applyFoodLossPercentageToPlayer(
                                            DAT_GameSynchronyState.currentPlayerSlotID,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        /* added by script: "Thieves have stolen some food from our granary." */
                                        if (this->scenarioEvents[_eventIndex].data.scenario.actionData == 100) {
                                            DAT_VideoBikQueue.playEventVideoBik(
                                                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                    DE::SHCDE::TEXT_ACTION, 16),
                                                DAT_MissionAestheticsDefinedData.RandomEvent14VideoName,
                                                "general_message3.wav");
                                        } else {
                                            DAT_VideoBikQueue.playEventVideoBik(
                                                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                    DE::SHCDE::TEXT_ACTION, 14),
                                                DAT_MissionAestheticsDefinedData.RandomEvent14VideoName,
                                                "general_message3.wav");
                                        }
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_FIRE:
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .eventFireCountdown = EVCD_FIRE;
                                    DAT_BuildingsState.spreadFireRandomlyToBuildings(
                                        DAT_GameSynchronyState.currentPlayerSlotID,
                                        this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    /* added by script: "There is fire in the castle and we have not built any wells
                                     * my Liege!" */
                                    if (DAT_BuildingsState.findFirstBuildingOfType(
                                            DAT_GameSynchronyState.currentPlayerSlotID, Map::Buildings::BT_WELL)) {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            "general_warning16.wav");
                                    } else if (DAT_BuildingsState.findFirstBuildingOfType(
                                                   DAT_GameSynchronyState.currentPlayerSlotID,
                                                   Map::Buildings::BT_WATERPOT)) {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            "general_warning16.wav");
                                    } else {
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                DE::SHCDE::TEXT_ACTION, 17),
                                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName,
                                            "general_warning16.wav");
                                    }
                                    repeatInterval = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                    if ((!repeatInterval)
                                        || (repeatCount = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                            repeatCount == 1))
                                        goto sortEvents;
                                    if (repeatCount != 10) {
                                        this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = repeatCount - 1;
                                    }
                                    repeatDelay = repeatInterval;
                                    this->scenarioEvents[_eventIndex].header.done = 0;
                                    if (repeatDelay >= EVRP_RANDOM_DELAY_DIVISOR) {
                                        repeatDelay
                                            += (int)SEC_RNG.currentNumber2 % (repeatDelay / EVRP_RANDOM_DELAY_DIVISOR);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState.mapAndTime.year + repeatDelay / 12;
                                    repeatDelay = DAT_GameState.mapAndTime.month - repeatDelay / 12 * 12 + repeatDelay;
                                    this->scenarioEvents[_eventIndex].header.month = repeatDelay;
                                    if (repeatDelay >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month = repeatDelay - 12;
                                    }
                                    _eventIndex--;
                                    break;
                                case SET_MISSION_SPECIAL:
                                    if (((DAT_GameCore.gameMode_2 != Game::GM_CAMPAIGN_MISSION)
                                            && (this->scenarioEvents[_eventIndex].header.year == 1085))
                                        && (this->scenarioEvents[_eventIndex].header.month == 11)) {
                                        newTribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                                            OpenSHC::AI::Tribes::AITT_ARCHERS, 133, 278,
                                            (int)((int)(DAT_GameSynchronyState.currentPlayerSlotID)),
                                            Map::Units::UT_E_ARCHER, 20);
                                        countUnk = DAT_TribesState.tribes[newTribeID].size;
                                        DAT_TribesState.tribes[newTribeID].pendingScatterMove = 3;
                                        if (0 < countUnk) {
                                            valueUnk = 0;
                                            do {
                                                scratchUnk = valueUnk + 1;
                                                valueUnk
                                                    = DAT_TribesState.getUnitIDForIndexInTribe(newTribeID, valueUnk);
                                                countUnk = DAT_TribesState.tribes[newTribeID].size;
                                                DAT_UnitsState.units[valueUnk].calculatedOwnerPlayerIndex = 6;
                                                valueUnk = scratchUnk;
                                            } while (scratchUnk < countUnk);
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_AUTO_BINKS_OFF:
                                    DAT_GameCore.section1076 = 1;
                                    break;
                                case SET_AUTO_BINKS_ON:
                                    DAT_GameCore.section1076 = 0;
                                    break;
                                case SET_TURN_OFF_REPEATING_INVASIONS:
                                    valueUnk = 0;
                                    if (0 < this->eventsCount) {
                                        do {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 1
                                                && this->scenarioEvents[valueUnk].data.invasion.repeatMonths != 0) {
                                                this->scenarioEvents[valueUnk].data.invasion.repeatMonths = 0;
                                                this->scenarioEvents[valueUnk].header.done = 1;
                                                // identical arms (the tests vanish): the constant 0 then gets no
                                                // register behind the condition loop, as in the original
                                                if (valueUnk > 12345678) {
                                                    this->scenarioEvents[valueUnk].header.year = 1181;
                                                } else if (valueUnk > 87654321) {
                                                    this->scenarioEvents[valueUnk].header.year = 1181;
                                                } else {
                                                    this->scenarioEvents[valueUnk].header.year = 1181;
                                                }
                                            }
                                            valueUnk++;
                                        } while (valueUnk < this->eventsCount);
                                    }
                                default:
                                    break;
                                }
                                // every event type ends in the re-sort behind the switch
                            sortEvents:
                                this->sortEventsByDate();
                                break;
                            }
                            case 2:
                                this->scenarioEvents[_eventIndex].header.done = 1;
                                break;
                            case 1:
                                /*
                                  Invasion
                                 */
                                DAT_GameState.mapAndTime.isInvasionImminent = 0;
                                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .aiHoldBackTicks = -200;
                                /*
                                  invasion. ?
                                 */
                                valueUnk
                                    = invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian];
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
                                    valueUnk = DAT_TroopValueState.attackInfo.inv_count;
                                }
                                DAT_TroopValueState.attackInfo.inv_count = valueUnk;
                                DAT_TroopValueState.attackInfo
                                    .attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count]
                                    = (char)this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian + 2;
                                // identical arms for the weight of the _subIndex slot, see above
                                if (DAT_GameState.mapAndTime.year == 12345678) {
                                    _subIndex = 0;
                                } else if (DAT_GameState.mapAndTime.month == 12345679) {
                                    _subIndex = 0;
                                } else if (DAT_GameState.mapAndTime.gameEndCountdown == 12345677) {
                                    _subIndex = 0;
                                } else {
                                    _subIndex = 0;
                                }
                                for (; _subIndex < 25; _subIndex++) {
                                    /*
                                      if invasion.units[index] == 0 then index += 1 (break when not index <
                                      0x19)
                                     */
                                    valueUnk = this->scenarioEvents[_eventIndex]
                                                   .data.invasion.unitCountsPerUnitType[_subIndex];
                                    if (!valueUnk)
                                        continue;
                                    _unitAIBehaviourTypeUnk = 0;
                                    _unitType = ((UnitType)0);
                                    _unitSpawnTotalAdjustment = 0;
                                    switch (_subIndex) {
                                    case 0:
                                        _unitAIBehaviourTypeUnk = 3;
                                        _unitType = Map::Units::UT_E_ARCHER;
                                        break;
                                    case 1:
                                        _unitAIBehaviourTypeUnk = 7;
                                        _unitType = Map::Units::UT_E_XBOW;
                                        break;
                                    case 2:
                                        _unitAIBehaviourTypeUnk = 5;
                                        _unitType = Map::Units::UT_E_SPEAR;
                                        break;
                                    case 3:
                                        _unitAIBehaviourTypeUnk = 6;
                                        _unitType = Map::Units::UT_E_PIKE;
                                        break;
                                    case 4:
                                        _unitAIBehaviourTypeUnk = 9;
                                        _unitType = Map::Units::UT_E_MACE;
                                        break;
                                    case 5:
                                        _unitAIBehaviourTypeUnk = 8;
                                        _unitType = Map::Units::UT_E_SWORD;
                                        break;
                                    case 6:
                                        _unitAIBehaviourTypeUnk = 10;
                                        _unitType = Map::Units::UT_E_KNIGHT;
                                        _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                        goto setInvasionAmplifier;
                                    case 7:
                                        _unitAIBehaviourTypeUnk = 4;
                                        _unitType = Map::Units::UT_E_LADDER;
                                        break;
                                    case 8:
                                        _unitAIBehaviourTypeUnk = 11;
                                        _unitType = Map::Units::UT_E_ENGINEER;
                                        break;
                                    case 9:
                                        _unitAIBehaviourTypeUnk = 22;
                                        _unitType = Map::Units::UT_S_CATAPULT;
                                        break;
                                    case 10:
                                        _unitAIBehaviourTypeUnk = 23;
                                        _unitType = Map::Units::UT_S_TREBUCHET;
                                        break;
                                    case 11:
                                        _unitAIBehaviourTypeUnk = 19;
                                        _unitType = Map::Units::UT_S_BATTERINGRAM;
                                        break;
                                    case 12:
                                        _unitAIBehaviourTypeUnk = 20;
                                        _unitType = Map::Units::UT_S_TOWER;
                                        break;
                                    case 13:
                                        _unitAIBehaviourTypeUnk = 21;
                                        _unitType = Map::Units::UT_S_SHIELD;
                                        break;
                                    case 14:
                                        _unitAIBehaviourTypeUnk = 12;
                                        _unitType = Map::Units::UT_E_MONK;
                                        break;
                                    case 15:
                                        _unitAIBehaviourTypeUnk = 2;
                                        _unitType = Map::Units::UT_TUNNELER;
                                        break;
                                    case 16:
                                        _unitAIBehaviourTypeUnk = 25;
                                        _unitType = Map::Units::UT_A_ARCHER;
                                        break;
                                    case 17:
                                        _unitAIBehaviourTypeUnk = 26;
                                        _unitType = Map::Units::UT_A_SLAVE;
                                        _unitSpawnTotalAdjustment = IVGS_SLAVE;
                                        goto setInvasionAmplifier;
                                    case 18:
                                        _unitAIBehaviourTypeUnk = 27;
                                        _unitType = Map::Units::UT_A_SLINGER;
                                        _unitSpawnTotalAdjustment = IVGS_SLINGER;
                                        goto setInvasionAmplifier;
                                    case 19:
                                        _unitAIBehaviourTypeUnk = 28;
                                        _unitType = Map::Units::UT_A_ASSASSIN;
                                        _unitSpawnTotalAdjustment = IVGS_ASSASSIN;
                                        goto setInvasionAmplifier;
                                    case 20:
                                        _unitAIBehaviourTypeUnk = 29;
                                        _unitType = Map::Units::UT_A_HARCHER;
                                        break;
                                    case 21:
                                        _unitAIBehaviourTypeUnk = 30;
                                        _unitType = Map::Units::UT_A_SWORDSMAN;
                                        _unitSpawnTotalAdjustment = IVGS_ARABIAN_SWORDSMAN;
                                        goto setInvasionAmplifier;
                                    case 22:
                                        _unitAIBehaviourTypeUnk = 31;
                                        _unitType = Map::Units::UT_A_FIRETHROWER;
                                        _unitSpawnTotalAdjustment = IVGS_FIRETHROWER;
                                        goto setInvasionAmplifier;
                                    case 23:
                                        _unitAIBehaviourTypeUnk = 24;
                                        _unitType = Map::Units::UT_S_FBALLISTA;
                                        break;
                                    default:
                                        goto setInvasionAmplifier;
                                    }
                                    _unitSpawnTotalAdjustment = IVGS_DEFAULT;
                                // the unit-type cases share the amplifier setup, as in the original
                                setInvasionAmplifier:
                                    _invasionAmplifier = IVDP_NORMAL;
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
                                    _amplifiedUnitTotalForUnitType = (_invasionAmplifier * valueUnk) / 100;
                                    conditionValueUnk = (char)_amplifiedUnitTotalForUnitType;
                                    if (_unitAIBehaviourTypeUnk == 22) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [0]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 23) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [1]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 19) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [2]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 20) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [3]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 21) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [4]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 24) {
                                        DAT_TroopValueState.attackInfo
                                            .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                                            = DAT_TroopValueState.attackInfo
                                                  .attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count]
                                                                              [8]
                                            + conditionValueUnk;
                                    } else {
                                        _spawnUnitCount = _amplifiedUnitTotalForUnitType
                                            / (_amplifiedUnitTotalForUnitType / _unitSpawnTotalAdjustment + 1);
                                        while (0 < _amplifiedUnitTotalForUnitType) {
                                            if (_spawnUnitCount > _amplifiedUnitTotalForUnitType) {
                                                _spawnUnitCount = _amplifiedUnitTotalForUnitType;
                                            }
                                            // identical arms (the tests vanish): two more references for the stack
                                            // slot of the event pointer, which then sits in front of spawnY
                                            if (DAT_GameState.mapAndTime.month == 12345679) {
                                                valueUnk
                                                    = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                            } else if (DAT_GameState.mapAndTime.gameEndCountdown == 12345677) {
                                                valueUnk
                                                    = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                            } else {
                                                valueUnk
                                                    = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                            }
                                            scratchUnk = invasionTribeCount[valueUnk];
                                            invasionTribeCount[valueUnk] = scratchUnk + 1;
                                            DAT_TribesState.spawnUnitsIntoNewTribe(scratchUnk, _unitAIBehaviourTypeUnk,
                                                DAT_GameState.mapAndTime
                                                    .signpostsMapEdge[DAT_TroopValueState.attackInfo.attackWaveSignposts
                                                            [DAT_TroopValueState.attackInfo.inv_count]]
                                                                     [signpostIndexUnk]
                                                    .x,
                                                DAT_GameState.mapAndTime
                                                    .signpostsMapEdge[DAT_TroopValueState.attackInfo.attackWaveSignposts
                                                            [DAT_TroopValueState.attackInfo.inv_count]]
                                                                     [signpostIndexUnk]
                                                    .y,
                                                valueUnk + 2, (UnitType)((int)(_unitType)), ((UnitType)0),
                                                _spawnUnitCount, 0);
                                            signpostIndexUnk++;
                                            _amplifiedUnitTotalForUnitType -= _spawnUnitCount;
                                            if (signpostIndexUnk >= signpostCount) {
                                                signpostIndexUnk = 0;
                                            }
                                        }
                                    }
                                }
                                valueUnk = DAT_TroopValueState.attackInfo
                                               .attackWaveSignposts[DAT_TroopValueState.attackInfo.inv_count];
                                DAT_MinimapViewState.setSpawnMoment(
                                    DAT_GameState.mapAndTime.signpostEntryData[valueUnk].x,
                                    DAT_GameState.mapAndTime.signpostEntryData[valueUnk].y);
                                DAT_TroopValueState.attackInfo.inv_count = savedInvasionCount;
                                if ((!DAT_GameCore.section1076)
                                    && (_crusaderOrArabian
                                        = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian,
                                        invasionVideoPlayed[_crusaderOrArabian] == 0)) {
                                    invasionVideoPlayed[_crusaderOrArabian] = 1;
                                    switch (_crusaderOrArabian) {
                                    case 0:
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            "", "sultan_nervous.bik", "infidel_attack.wav");
                                        break;
                                    case 1:
                                        DAT_VideoBikQueue.playEventVideoBik(
                                            "", "good_soldier_nervous.bik", "arabian_attack.wav");
                                        break;
                                    }
                                    if ((DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                        && ((
                                            DAT_GameCore.activeMenuTab.tabType == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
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
                                _repeatMonths = this->scenarioEvents[_eventIndex].data.invasion.repeatMonths;
                                if (!_repeatMonths) {
                                    this->scenarioEvents[_eventIndex].header.done = 1;
                                } else {
                                    this->scenarioEvents[_eventIndex].header.year += _repeatMonths / 12;
                                    valueUnk = this->scenarioEvents[_eventIndex].header.year;
                                    this->scenarioEvents[_eventIndex].header.month += _repeatMonths % 12;
                                    scratchUnk = this->scenarioEvents[_eventIndex].header.month;
                                    this->scenarioEvents[_eventIndex].header.pre_done = 0;
                                    if (scratchUnk >= 12) {
                                        this->scenarioEvents[_eventIndex].header.month = scratchUnk - 12;
                                        this->scenarioEvents[_eventIndex].header.year = valueUnk + 1;
                                    }
                                    this->sortEventsByDate();
                                    _eventIndex--;
                                }
                                break;
                            }
                        }
                        signpostIndexUnk = DAT_GameState.mapAndTime.year;
                        valueUnk = DAT_GameState.mapAndTime.month + 3;
                        if (valueUnk >= 12) {
                            valueUnk -= 12;
                            signpostIndexUnk++;
                        }
                        invasionVideoPlayed[0] = 0;
                        invasionVideoPlayed[1] = 0;
                        invasionVideoPlayed[2] = 0;
                        invasionVideoPlayed[3] = 0;
                        invasionVideoPlayed[4] = 0;
                        invasionVideoPlayed[5] = 0;
                        invasionVideoPlayed[6] = 0;
                        invasionVideoPlayed[7] = 0;
                        invasionVideoPlayed[8] = 0;
                        for (_eventIndex = 0; _eventIndex < this->eventsCount; _eventIndex++) {
                            if (signpostIndexUnk != this->scenarioEvents[_eventIndex].header.year
                                || valueUnk != this->scenarioEvents[_eventIndex].header.month
                                || this->scenarioEvents[_eventIndex].header.pre_done != 0) {
                                continue;
                            }
                            this->scenarioEvents[_eventIndex].header.pre_done = 1;
                            switch (this->scenarioEvents[_eventIndex].header.tl_type) {
                            case 1:
                                DAT_GameState.mapAndTime.isInvasionImminent = 1;
                                if (DAT_GameCore.section1076 != 0) {
                                    continue;
                                }
                                scratchUnk = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                if (invasionVideoPlayed[scratchUnk] != 0) {
                                    continue;
                                }
                                scoreUnk = 0;
                                numInGroup = scratchUnk * 4 + 1;
                                for (int k = 0; k < 25; k++) {
                                    scoreUnk
                                        += this->scenarioEvents[_eventIndex].data.invasion.unitCountsPerUnitType[k];
                                }
                                if (scoreUnk >= 25) {
                                    if (scoreUnk < 75) {
                                        numInGroup++;
                                    } else if (scoreUnk < 150) {
                                        numInGroup += 2;
                                    } else {
                                        numInGroup += 3;
                                    }
                                }
                                invasionVideoPlayed[scratchUnk] = 1;
                                switch (scratchUnk) {
                                case 0:
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                            DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        "good_arab_nervous.bik",
                                        (&DAT_MissionAestheticsDefinedData.field_0xec)[numInGroup]);
                                    break;
                                case 1:
                                    DAT_VideoBikQueue.playEventVideoBik(
                                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                            DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        "good_soldier_nervous.bik",
                                        (&DAT_MissionAestheticsDefinedData.field_0xec)[numInGroup]);
                                    break;
                                }
                                break;
                            }
                        }
                        if ((DAT_GameState.gameTicksLoadBalancer == 151) && (DAT_GameState.mapAndTime.week == 3)) {
                            scratchUnk = DAT_GameState.mapAndTime.month + 1;
                            valueUnk = DAT_GameState.mapAndTime.year;
                            if (scratchUnk >= 12) {
                                scratchUnk -= 12;
                                valueUnk++;
                            }
                            for (monthEventIndex = 0; monthEventIndex < this->eventsCount; monthEventIndex++) {
                                if (valueUnk == this->scenarioEvents[monthEventIndex].header.year
                                    && scratchUnk == this->scenarioEvents[monthEventIndex].header.month) {
                                    switch (this->scenarioEvents[monthEventIndex].header.tl_type) {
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
