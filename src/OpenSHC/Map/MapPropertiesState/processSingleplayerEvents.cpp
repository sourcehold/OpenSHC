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
        int indexUnk;
        int scratchUnk;
        uint y1;
        UnitTypeInt _unitType;
        BOOLEnum foundUnk;
        int savedCounter;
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
        int _counter;
        int _scenarioEventType;
        int _eventType;
        int* _pConditionIsMet;
        signpostIndexUnk = 0;
        int const signpostCount = DAT_GameState::instance.mapAndTime.signpostsMapEdgeDataCounter;
        _previousScenarioEventIndex = -1;
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::updateMilitaryCampaignMissionState, this)();
            }
            return;
        }

        if ((DAT_GameCore::instance.gameMode_2 != Game::GM_EDITOR)
            && (DAT_GameCore::instance.gameMode_2 != Game::GM_SIEGE_THAT)) {
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_CRUSADER_TUTORIAL) {
                MACRO_CALL(OpenSHC::UI::Tutorial_Func::UpdateTutorialStepAndProgress)();
            }
            if (DAT_GameCore::instance.section1095 != 1) {
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .playerDeathRelated
                    != 0) {
                    if (DAT_BinkControlState::instance.binkObjPtrArray[1] == (HBINK)0
                        && !DAT_VideoBikQueue::instance.storedMessages_0x924) {
                        DAT_GameState::instance.mapAndTime.unknownCountdown01--;
                    }
                    if (DAT_GameState::instance.mapAndTime.unknownCountdown01 != 0) {
                        return;
                    }
                    DAT_VideoBikQueue::instance.storedMessages_0x924 = 0;
                    MACRO_CALL_MEMBER(UI::MenuModalComposition_Func::activateModalDialog,
                        DAT_MenuModalComposition1::ptr)(UI::Enums::MMT_NONE, FALSE);
                    MACRO_CALL_MEMBER(UI::MenuModalComposition_Func::activateModalDialog,
                        DAT_MenuModalComposition2::ptr)(UI::Enums::MMT_NONE, FALSE);
                    MACRO_CALL_MEMBER(UI::MenuModalComposition_Func::activateModalDialog,
                        DAT_MenuModalComposition3::ptr)(UI::Enums::MMT_NONE, FALSE);
                    DAT_MenuTextInputState::instance.DAT_SomeTextArrayIndex = 9;
                    MACRO_CALL_MEMBER(
                        UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                    if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                        if (DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .playerDeathRelated
                            == 1) {
                            MACRO_CALL_MEMBER(Game::GameCore_Func::incrementMissionProgress, DAT_GameCore::ptr)();
                            DAT_GameCore::instance.section1066 = 2;
                        }
                        if (DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .playerDeathRelated
                            == 2) {
                            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                UI::Enums::MVT_GAME_LOSTUnk, 0);
                            DAT_GameCore::instance.section1066 = 0;
                        }
                        MACRO_CALL(UI::DisplayElements_Func::CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    } else if (DAT_GameCore::instance.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                        if (DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .playerDeathRelated
                            == 1) {
                            MACRO_CALL_MEMBER(Game::GameCore_Func::incrementMission, DAT_GameCore::ptr)();
                        }
                        if (DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .playerDeathRelated
                            == 2) {
                            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                UI::Enums::MVT_GAME_LOSTUnk, 0);
                        }
                        MACRO_CALL(UI::DisplayElements_Func::CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    } else if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk) {
                        if (DAT_GameCore::instance.field_0x6c) {
                            DAT_MenuTextInputState::instance.DAT_MenuOptionsActionParameter = 7;
                            MACRO_CALL(OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame_Func::
                                    MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk)(22);
                        } else {
                            if (DAT_GameState::instance
                                    .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                    .playerDeathRelated
                                == 1) {
                                if ((int)DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 < 2) {
                                    MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                        UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
                                } else {
                                    DAT_GameCore::instance.section1095 = 1;
                                    DAT_MenuTextInputState::instance.DAT_MenuOptionsActionParameter = 47;
                                    MACRO_CALL_MEMBER(UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                                        DAT_MenuTextInputState::ptr)(UI::Enums::MMT_QUIT_DIALOG);
                                }
                            }
                            if (DAT_GameState::instance
                                    .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                    .playerDeathRelated
                                == 2) {
                                MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                    UI::Enums::MVT_GAME_LOSTUnk, 0);
                            }
                            DAT_GameCore::instance.section1066 = 2;
                        }
                    }
                    MACRO_CALL(UI::DisplayElements_Func::CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                        UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
                    return;
                } else {
                    if ((this->SEC_Section1081) && (0 < this->SEC_Section1080)) {
                        this->SEC_Section1080--;
                    }
                    if (DAT_GameState::instance.mapAndTime.startOfDay) {
                        if (DAT_GameCore::instance.unknownAlwaysZero) {
                            DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .playerDeathRelated = 1;
                            DAT_GameCore::instance.unknownAlwaysZero = 0;
                            DAT_GameState::instance.mapAndTime.unknownCountdown01 = 10;
                            return;
                        }
                        _pConditionIsMet = DAT_GameState::instance.mapAndTime.scenarioEventTimers;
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
                        savedInvasionCount = DAT_TroopValueState::instance.attackInfo.inv_count;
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
                        if ((((DAT_GameState::instance.mapAndTime.month == this->SEC_StartingMonth)
                                 && (DAT_GameState::instance.mapAndTime.year == this->SEC_StartingYear + 1))
                                && (DAT_GameState::instance.gameTicksLoadBalancer == 1))
                            && !DAT_GameState::instance.mapAndTime.week) {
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
                                for (valueUnk = 0; valueUnk < DAT_BuildingsState::instance.maxBuildingsCount;
                                    valueUnk++) {
                                    if (DAT_BuildingsState::instance.buildings[valueUnk].logicalState != 0
                                        && DAT_BuildingsState::instance.buildings[valueUnk].owner
                                            == DAT_GameSynchronyState::instance.currentPlayerSlotID
                                        && (DAT_BuildingsState::instance.buildings[valueUnk].buildingType
                                                == Map::Buildings::BT_WELL
                                            || DAT_BuildingsState::instance.buildings[valueUnk].buildingType
                                                == Map::Buildings::BT_WATERPOT))
                                        goto checkEvents;
                                }
                                /*
                                  "there are no wells in the castle my liege. should a fire break out, we are   int
                                  great danger."   added by script: "There are no wells in the castle my Liege.
                                  Should a fire   break out we would be in great danger."
                                 */
                                MACRO_CALL_MEMBER(
                                    Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                                    MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 18),
                                    "ap_civil12.bik", "general_message3.wav");
                            }
                        }
                    // a well or water pot skips the no-wells warning and joins the event loop, as in the original
                    checkEvents:
                        for (_eventIndex = 0; _eventIndex < this->eventsCount; _eventIndex++) {
                            valueUnk = this->scenarioEvents[_eventIndex].header.year;
                            if ((DAT_GameState::instance.mapAndTime.year < valueUnk)
                                || ((DAT_GameState::instance.mapAndTime.year == valueUnk
                                    && (DAT_GameState::instance.mapAndTime.month
                                        < this->scenarioEvents[_eventIndex].header.month))))
                                break;
                            /*
                              "next Event"
                             */
                            if (this->scenarioEvents[_eventIndex].header.done != 0)
                                continue;
                            _eventType = this->scenarioEvents[_eventIndex].header.tl_type;
                            switch (_eventType) {
                            case 3:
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
                                _counter = 0;
                                for (_subIndex = 0; _subIndex < 40; _subIndex++) {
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
                                        scratchUnk = MACRO_CALL_MEMBER(
                                            Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                            (int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value);
                                        valueUnk
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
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
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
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
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerRelatedFlag
                                            != 0) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 4:
                                        scratchUnk = MACRO_CALL_MEMBER(
                                            Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                            (int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value);
                                        valueUnk
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                  .currentResources[15];
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 5:
                                        valueUnk = MACRO_CALL_MEMBER(
                                            Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                            (int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            scratchUnk = DAT_GameState::instance
                                                             .playerDataArray[DAT_GameSynchronyState::instance
                                                                     .currentPlayerSlotID]
                                                             .currentResources[13]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[12]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[11]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[10];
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
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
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
                                        valueUnk = MACRO_CALL_MEMBER(
                                            Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                            (int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            scratchUnk = DAT_GameState::instance
                                                             .playerDataArray[DAT_GameSynchronyState::instance
                                                                     .currentPlayerSlotID]
                                                             .currentResources[24]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[23]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[22]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[21]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[20]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[19]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[18]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[17];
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
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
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
                                        valueUnk = MACRO_CALL_MEMBER(
                                            Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                            (int)this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .value);
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk == 0) {
                                            scratchUnk = DAT_GameState::instance
                                                             .playerDataArray[DAT_GameSynchronyState::instance
                                                                     .currentPlayerSlotID]
                                                             .currentResources[9]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[7]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[6]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[4]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[3]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[2]
                                                + DAT_GameState::instance
                                                      .playerDataArray[DAT_GameSynchronyState::instance
                                                              .currentPlayerSlotID]
                                                      .currentResources[14];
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
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .currentResources[scratchUnk]
                                                >= valueUnk) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                        }
                                        break;
                                    // the condition cases share this store and count, as in the original
                                    conditionMet:
                                        *_pConditionIsMet = 1;
                                        savedCounter++;
                                        break;
                                    case 15:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .totalEnemyUnitsCount
                                            == 0) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            if (((DAT_GameCore::instance.gameMode_2 != Game::GM_BUILDERUnk)
                                                    || (DAT_MapPropertiesState::instance.SEC_U3_MapType2_1
                                                        != Map::MT_SIEGE))
                                                || ((DAT_GameSynchronyState::instance.currentPlayerSlotID != 1
                                                    || (callResult = MACRO_CALL_MEMBER(
                                                            Map::Units::TroopValueState_Func::isAttackWaveComplete,
                                                            DAT_TroopValueState::ptr)(),
                                                        !callResult))))
                                                goto conditionNotMet;
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 8:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .totalEnemyUnitsCount
                                            == 0) {
                                            _scenarioEventType
                                                = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                            if (((_scenarioEventType == SET_WIN_AND_MESSAGE)
                                                    || (_scenarioEventType == SET_WIN))
                                                || (_scenarioEventType == SET_MISSION_SPECIAL)) {
                                                for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount;
                                                    valueUnk++) {
                                                    if (this->scenarioEvents[valueUnk].header.tl_type == 1
                                                        && this->scenarioEvents[valueUnk].data.invasion.repeatMonths
                                                            == 0
                                                        && this->scenarioEvents[valueUnk].header.done == 0)
                                                        goto nextCondition;
                                                }
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            } else {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        }
                                        break;
                                    case 9:
                                        callResult = MACRO_CALL_MEMBER(
                                            Game::GameStateStructures_Func::checkKeepEnclosed, DAT_GameState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        if (callResult) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 10:
                                        valueUnk = 0;
                                        if (DAT_UnitsState::instance.maxUnitCount < 2)
                                            goto conditionMet;
                                        unitTypeField = &DAT_UnitsState::instance.units[1].unitType;
                                        scratchUnk = DAT_UnitsState::instance.maxUnitCount - 1;
                                        do {
                                            if ((unitTypeField[-1] == Map::Units::ULS_NORMAL)
                                                && (*unitTypeField == Map::Units::UT_LIONSHWOLF)) {
                                                valueUnk++;
                                            }
                                            unitTypeField += 584;
                                            scratchUnk--;
                                        } while (scratchUnk);
                                        if (valueUnk)
                                            goto conditionNotMet;
                                        *_pConditionIsMet = 1;
                                        savedCounter++;
                                        break;
                                    case 11:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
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
                                        for (scratchUnk = 1; scratchUnk < DAT_UnitsState::instance.maxUnitCount;
                                            scratchUnk++) {
                                            if (DAT_UnitsState::instance.units[scratchUnk].logicalState
                                                    == Map::Units::ULS_NORMAL
                                                && DAT_UnitsState::instance.units[scratchUnk].owner
                                                    == DAT_GameSynchronyState::instance.currentPlayerSlotID
                                                && DAT_UnitsState::instance.units[scratchUnk].isStalked == 0
                                                && DAT_UnitsState::instance.units[scratchUnk].unknownTestAgainst0_2
                                                    == 0) {
                                                eventUnitType = DAT_UnitsState::instance.units[scratchUnk].unitType;
                                                if (eventUnitType != Map::Units::UT_E_LADDER
                                                    && (eventUnitType != Map::Units::UT_E_ENGINEER
                                                        || DAT_UnitsState::instance.units[scratchUnk].resourceToDeposit
                                                            != 0)
                                                    && eventUnitType != Map::Units::UT_S_TOWER
                                                    && eventUnitType != Map::Units::UT_S_BATTERINGRAM
                                                    && eventUnitType != Map::Units::UT_S_SHIELD
                                                    && eventUnitType != Map::Units::UT_S_MANGONEL
                                                    && eventUnitType != Map::Units::UT_S_BALLISTA
                                                    && eventUnitType != Map::Units::UT_S_CATAPULT
                                                    && eventUnitType != Map::Units::UT_S_FBALLISTA
                                                    && eventUnitType != Map::Units::UT_S_TREBUCHET) {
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
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk != '\0') {
                                            if (((byte)(conditionValueUnk - 1U) <= 3)
                                                && (DAT_GameState::instance.mapAndTime
                                                        .hitsDealtToPlayerArray[conditionValueUnk + 1]
                                                    >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value)) {
                                                DAT_GameState::instance.mapAndTime
                                                    .hitsDealtToPlayerArray[conditionValueUnk + 1] = 0;
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        } else {
                                            if (DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[8]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[7]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[6]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[5]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[4]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[3]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[2]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[1]
                                                    + DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[0]
                                                >= (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[0] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[1] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[2] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[3] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[4] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[5] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[6] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[7] = 0;
                                                DAT_GameState::instance.mapAndTime.hitsDealtToPlayerArray[8] = 0;
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                savedCounter++;
                                            }
                                        }
                                        break;
                                    case 14:
                                        conditionValueUnk = this->scenarioEvents[_eventIndex]
                                                                .data.scenario.conditions[_subIndex]
                                                                .subType;
                                        if (conditionValueUnk != '\0') {
                                            if (((byte)(conditionValueUnk - 1U) <= 3)
                                                && (DAT_GameState::instance.mapAndTime
                                                        .emenyHitArray[conditionValueUnk + 1]
                                                    >= (int)this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value)) {
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[conditionValueUnk + 1]
                                                    = 0;
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        } else {
                                            if (DAT_GameState::instance.mapAndTime.emenyHitArray[8]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[7]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[6]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[5]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[4]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[3]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[2]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[1]
                                                    + DAT_GameState::instance.mapAndTime.emenyHitArray[0]
                                                >= (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[0] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[1] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[2] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[3] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[4] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[5] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[6] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[7] = 0;
                                                DAT_GameState::instance.mapAndTime.emenyHitArray[8] = 0;
                                                this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex] = 1;
                                                savedCounter++;
                                            }
                                        }
                                        break;
                                    case 20:
                                        countUnk
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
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
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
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
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                  .fearFactorLevel;
                                        if (valueUnk >= scratchUnk) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 21:
                                        valueUnk = MACRO_CALL_MEMBER(Game::GameStateStructures_Func::computeAleCoverage,
                                            DAT_GameState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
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
                                            MACRO_CALL(UI::DisplayElements_Func::
                                                    CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                                UI::Enums::DEID_TIME_UNTIL_VICTORY, 1);
                                            if (!this->SEC_Section1081) {
                                                this->SEC_Section1080 = this->scenarioEvents[_eventIndex]
                                                                            .data.scenario.conditions[39]
                                                                            .value
                                                    * 800;
                                                this->SEC_Section1090 = this->SEC_Section1080;
                                            }
                                            this->SEC_Section1081 = 1;
                                            if (this->SEC_Section1080 <= 0) {
                                                *_pConditionIsMet = 1;
                                                savedCounter++;
                                            }
                                        } else {
                                            if (this->SEC_Section1081) {
                                                MACRO_CALL(UI::DisplayElements_Func::
                                                        CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                                    UI::Enums::DEID_TIME_UNTIL_VICTORY, 0);
                                            }
                                            this->SEC_Section1081 = 0;
                                        }
                                        break;
                                    case 16:
                                        if (DAT_GameState::instance.mapAndTime.cathedralRelated1 == 1) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        }
                                        break;
                                    case 18:
                                        if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk) {
                                            break;
                                        }
                                        valueUnk = 0;
                                        for (scratchUnk = 1;
                                            scratchUnk < DAT_BuildingsState::instance.maxBuildingsCount; scratchUnk++) {
                                            if (DAT_BuildingsState::instance.buildings[scratchUnk].logicalState != 0
                                                && DAT_BuildingsState::instance.buildings[scratchUnk].buildingType
                                                    == Map::Buildings::BT_DAIRYFARM
                                                && DAT_BuildingsState::instance.buildings[scratchUnk]
                                                        .currentlyNeededEmployeeCount
                                                    == 0) {
                                                valueUnk++;
                                            }
                                        }
                                        if (valueUnk >= 4) {
                                            *_pConditionIsMet = 1;
                                            savedCounter++;
                                        } else {
                                            *_pConditionIsMet = 0;
                                        }
                                        break;
                                    case 19:
                                        if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk) {
                                            break;
                                        }
                                        valueUnk = 0;
                                        for (scratchUnk = 1;
                                            scratchUnk < DAT_BuildingsState::instance.maxBuildingsCount; scratchUnk++) {
                                            if (DAT_BuildingsState::instance.buildings[scratchUnk].logicalState != 0
                                                && DAT_BuildingsState::instance.buildings[scratchUnk].buildingType
                                                    == Map::Buildings::BT_INN
                                                && DAT_BuildingsState::instance.buildings[scratchUnk]
                                                        .currentlyNeededEmployeeCount
                                                    == 0
                                                && DAT_BuildingsState::instance.buildings[scratchUnk]
                                                        .flagonsOfAleOrCheeseOrReleaseDogs
                                                    > 0) {
                                                valueUnk++;
                                            }
                                        }
                                        if (valueUnk >= 2) {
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
                                DAT_GameState::instance.mapAndTime.scenarioEventTimers[valueUnk] = 1;
                                switch (this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType) {
                                case SET_WIN_AND_MESSAGE:
                                    if (DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .playerDeathRelated
                                        == 0) {
                                        for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount; valueUnk++) {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 3
                                                && (this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[valueUnk].header.year
                                                    <= DAT_GameState::instance.mapAndTime.year
                                                && (DAT_GameState::instance.mapAndTime.year
                                                        != this->scenarioEvents[valueUnk].header.year
                                                    || DAT_GameState::instance.mapAndTime.month
                                                        > this->scenarioEvents[valueUnk].header.month))
                                                goto sortEvents;
                                        }
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_WIN;
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year;
                                        scratchUnk = DAT_GameState::instance.mapAndTime.month + 1;
                                        this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        if (scratchUnk >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk - 12;
                                            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_WIN:
                                    if (DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .playerDeathRelated
                                        == 0) {
                                        for (valueUnk = _eventIndex + 1; valueUnk < this->eventsCount; valueUnk++) {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 3
                                                && (this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN
                                                    || this->scenarioEvents[valueUnk].data.scenario.scenarioEventType
                                                        == SET_WIN_AND_MESSAGE)
                                                && this->scenarioEvents[valueUnk].header.year
                                                    <= DAT_GameState::instance.mapAndTime.year
                                                && (DAT_GameState::instance.mapAndTime.year
                                                        != this->scenarioEvents[valueUnk].header.year
                                                    || DAT_GameState::instance.mapAndTime.month
                                                        > this->scenarioEvents[valueUnk].header.month))
                                                goto sortEvents;
                                        }
                                        if (((DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION)
                                                || (DAT_GameCore::instance.gameMode_2
                                                    == Game::GM_ECONOMIC_CAMPAIGN_SH1))
                                            || (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)) {
                                            DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerDeathRelated = 1;
                                            DAT_GameState::instance.mapAndTime.unknownCountdown01 = 240;
                                            MACRO_CALL(UI::DisplayElements_Func::
                                                    CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                                UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 1);
                                            if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                                || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                                                    = DAT_GameCore::instance.tabTypeSiegeSubset;
                                                MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView,
                                                    DAT_GameCore::ptr)(UI::Enums::MVT_BUILD_MENU, 0);
                                            }
                                            DAT_TileMapState::instance.currentMapperCommand = Map::M_MAPPER_NULL;
                                            if (0 < DAT_UnitsState::instance.totalUnitsInSelection) {
                                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne,
                                                    DAT_UnitsState::ptr)();
                                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand,
                                                    DAT_UnitsState::ptr)();
                                                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState,
                                                    DAT_MouseState::ptr)();
                                            }
                                            this->field133_0x145d8 = 0;
                                            if (this->scenarioEvents[_eventIndex].data.scenario.conditions[1].enabled
                                                != 0) {
                                                this->field133_0x145d8 = 1;
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            } else if (this->scenarioEvents[_eventIndex]
                                                           .data.scenario.conditions[4]
                                                           .enabled
                                                != 0) {
                                                this->field133_0x145d8 = 2;
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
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
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            } else {
                                                this->field133_0x145d8 = 3;
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            }
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_LOSE_AND_MESSAGE:
                                    if (DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .playerDeathRelated
                                        == 0) {
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_LOSE;
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year;
                                        scratchUnk = DAT_GameState::instance.mapAndTime.month + 1;
                                        this->scenarioEvents[_eventIndex].header.month = scratchUnk;
                                        if (scratchUnk >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month = scratchUnk - 12;
                                            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_LOSE:
                                    if ((DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerDeathRelated
                                            == 0)
                                        && (((DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION
                                                 || (DAT_GameCore::instance.gameMode_2
                                                     == Game::GM_ECONOMIC_CAMPAIGN_SH1))
                                            || (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)))) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .playerDeathRelated = 2;
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setAIControlStatusTo100000,
                                            DAT_UnitsState::ptr)();
                                        DAT_GameState::instance.mapAndTime.unknownCountdown01 = 240;
                                        if ((DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)
                                            && (DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE)) {
                                            DAT_GameState::instance.mapAndTime.unknownCountdown01 = 640;
                                        }
                                        MACRO_CALL(
                                            UI::DisplayElements_Func::CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                            UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 2);
                                        if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                            || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                            DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                                                = DAT_GameCore::instance.tabTypeSiegeSubset;
                                            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                                UI::Enums::MVT_BUILD_MENU, 0);
                                        }
                                        DAT_TileMapState::instance.currentMapperCommand = Map::M_MAPPER_NULL;
                                        if (0 < DAT_UnitsState::instance.totalUnitsInSelection) {
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne,
                                                DAT_UnitsState::ptr)();
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                                            MACRO_CALL_MEMBER(
                                                Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                                            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_LION_SLEEPS:
                                    MACRO_CALL_MEMBER(
                                        Map::Units::TribesState_Func::flagTribesOfType, DAT_TribesState::ptr)(14);
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_LION_AWAKES:
                                    valueUnk = this->scenarioEvents[_eventIndex].data.scenario.actionData;
                                    if (!valueUnk) {
                                        valueUnk = 1;
                                    }
                                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::consumeFlaggedTribesOfType,
                                        DAT_TribesState::ptr)(14, valueUnk);
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_TRAVELING_FAIR:
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        (int)((int)(SEC_RNG::instance.currentNumber2 % 9)),
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (int)((int)((uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_JUGGLER);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        (SEC_RNG::instance.currentNumber2 >> 3) % 9,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (UnitType)((
                                            int)((uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_JUGGLER);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        (SEC_RNG::instance.currentNumber2 >> 6) % 9,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (UnitType)((
                                            int)((uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_JUGGLER);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        (SEC_RNG::instance.currentNumber2 >> 9) % 9,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (UnitType)((
                                            int)((uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_FIREEATER);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        (SEC_RNG::instance.currentNumber2 >> 0xc) % 9,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .xEntry
                                            * 8,
                                        DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .yEntry
                                            * 8,
                                        (UnitType)((
                                            int)((uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                .tileEntry])),
                                        Map::Units::UT_FIREEATER);
                                    /*
                                      "a travelling fair has come to town my lord"   added by script: "A
                                      ‘Travelling Fair’ has come to town, my Lord."
                                     */
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 1),
                                        DAT_MissionAestheticsDefinedData::instance.RandomEvent1VideoName,
                                        "Random_Events1.wav");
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_TIME_OFF:
                                    DAT_GameCore::instance.isTimeHalted = TRUE;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_TIME_ON:
                                    DAT_GameCore::instance.isTimeHalted = FALSE;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_CEDE_CASTLE:
                                    MACRO_CALL_MEMBER(Game::GameStateStructures_Func::switchPlayerOwnership,
                                        DAT_GameState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                    MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::setupBarracksCampgroundPositions,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                    MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::setupMercenaryPostCampgroundPositions,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::triggerStoneTowerDeathForPlayer,
                                        DAT_UnitsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::countPlayerResources,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                    DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                        = UI::Enums::BASMTT_HUNTERSHUT;
                                    DAT_GameCore::instance.secondaryActiveMenuTabToSwitchTo.tabType
                                        = UI::Enums::BASMTT_HUNTERSHUT;
                                    DAT_GameCore::instance.tabTypeSiegeSubset = UI::Enums::BMTT_CASTLE;
                                    if (((DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                            && ((
                                                DAT_GameCore::instance.activeMenuTab.tabType != UI::Enums::BASMTT_STOCKS
                                                || (MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView,
                                                        DAT_GameCore::ptr)(UI::Enums::MVT_BUILD_MENU, 0),
                                                    DAT_GameCore::instance.currentMenuViewType
                                                        == UI::Enums::MVT_BUILD_MENU))))
                                        && ((DAT_GameCore::instance.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                                            || (DAT_GameCore::instance.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)))) {
                                        DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                            = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                                        MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                            UI::Enums::MVT_BUILD_MENU, 0);
                                    }
                                    scratchUnk = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                                    valueUnk
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .lordID;
                                    if ((!valueUnk)
                                        || (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .lordUID
                                            == DAT_UnitsState::instance.units[valueUnk].uid))
                                        goto sortEvents;
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .lordID = 0;
                                    DAT_GameState::instance.playerDataArray[scratchUnk].lordUID = 0;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_CROSSBOW_AVAILABLE:
                                    DAT_GameCore::instance.xbowProducible_logic = 1;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_PLAGUE:
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .eventPlagueCountdown = 24;
                                    scratchUnk
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .popularity;
                                    if (6000 < scratchUnk) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .popularity = (scratchUnk - 6000) / 2 + 6000;
                                    }
                                    MACRO_CALL_MEMBER(
                                        Game::GameStateStructures_Func::spawnPoisonCloudsAtRandomStorageOrArmyBuilding,
                                        DAT_GameState::ptr)(
                                        valueUnk, this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    /*
                                      added by script: "Plague has descended on our castle your lordship."
                                     */
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 2),
                                        DAT_MissionAestheticsDefinedData::instance.RandomEvent2VideoName,
                                        "Random_Events2.wav");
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_WHEAT_DISEASE:
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        Map::Buildings::BT_WHEATFARM);
                                    if (valueUnk) {
                                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::harmWheatFarmsOfPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        /*
                                          added by script: "A pestilence is devastating our wheat crops, Sire."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 3),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent3VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_HOPS_WEEVIL:
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        Map::Buildings::BT_HOPFARM);
                                    if (valueUnk) {
                                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::harmHopFarmsOfPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        /*
                                          added by script: "Our hops plants are overrun with hop weevil, the
                                          crop is ruined, My Liege."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 4),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent4VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_APPLE_BLIGHT:
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        Map::Buildings::BT_APPLEFARM);
                                    if (valueUnk) {
                                        MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::harmAppleFarmTreesOfPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        /*
                                          added by script: "Our apple orchards are barren, my lord.  The people
                                          suspect   witchcraft."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 5),
                                            "", "Random_Events5.wav");
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)("",
                                            (char*)((
                                                int)(DAT_MissionAestheticsDefinedData::instance.RandomEvent5VideoName)),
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_TREE_FUNGUS:
                                    MACRO_CALL_MEMBER(Map::LandscapeState_Func::ageFourFifthsOfGrowingTrees,
                                        DAT_LandscapeState::ptr)();
                                    /*
                                      added by script: "Sire, woodcutters report that the recent drought has
                                      killed off many trees."
                                     */
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 6),
                                        DAT_MissionAestheticsDefinedData::instance.RandomEvent6VideoName,
                                        "Random_Events6.wav");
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_RABBIT_EXPLOSION:
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Units::TribesState_Func::hasAvailableSpawnSlotForWildlifeOrMercs,
                                        DAT_TribesState::ptr)();
                                    if ((valueUnk)
                                        && ((valueUnk = MACRO_CALL_MEMBER(
                                                 Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                                 DAT_BuildingsState::ptr)(
                                                 DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                 Map::Buildings::BT_HOPFARM),
                                            valueUnk != 0
                                                || (valueUnk = MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::
                                                                                     findBuildingOfTypeForPlayer,
                                                        DAT_BuildingsState::ptr)(
                                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                        Map::Buildings::BT_WHEATFARM),
                                                    valueUnk != 0)))) {
                                        DAT_GameState::instance.mapAndTime.eventCountdownRabbitInfestation = 1200;
                                        MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::spawnRabbitAtFirstFreeSpawnPoint,
                                            DAT_TribesState::ptr)();
                                        MACRO_CALL_MEMBER(UI::MinimapViewState_Func::setSpawnMoment,
                                            DAT_MinimapViewState::ptr)(DAT_TribesState::instance.unknownX_01,
                                            DAT_TribesState::instance.unknownY_01);
                                        /*
                                          added by script: "Rabbits are breeding at an alarming rate Liege.  Our
                                          crops   are threatened."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 7),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent7VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_LION_ATTACK: {
                                    uint spawnY;
                                    uint spawnX;
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                                        DAT_TribesState::ptr)(&spawnX, &spawnY);
                                    if ((valueUnk)
                                        && (callResult
                                            = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                                                DAT_ViewportRenderState::ptr)(spawnX, spawnY),
                                            valueUnk = DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            callResult)) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventLionsCountdown = 12;
                                        scratchUnk = DAT_GameState::instance.playerDataArray[valueUnk].popularity;
                                        if (6000 < scratchUnk) {
                                            DAT_GameState::instance.playerDataArray[valueUnk].popularity
                                                = (scratchUnk - 6000) / 2 + 6000;
                                        }
                                        valueUnk = 0;
                                        if (0 < this->scenarioEvents[_eventIndex].data.scenario.actionData) {
                                            do {
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                                                    DAT_TribesState::ptr)(&spawnX, &spawnY);
                                                newTribeID
                                                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createAnimal,
                                                        DAT_TribesState::ptr)(Map::M_MAPPER_LION, spawnX, spawnY,
                                                        (int)((int)((uint)
                                                            * (byte*)(DAT_ViewportRenderState::instance
                                                                          .translationMatrix[spawnY]
                                                                          .addXgetTile
                                                                // 0x1d32c38 is HeightLayer; indexing HeightLayer scores
                                                                // lower in reccmp (normalized 69.4% -> 68.6%)
                                                                + 0x1d32c38 + spawnX))));
                                                MACRO_CALL_MEMBER(UI::MinimapViewState_Func::setSpawnMoment,
                                                    DAT_MinimapViewState::ptr)(spawnX, (int)((int)(spawnY)));
                                                valueUnk++;
                                                DAT_TribesState::instance.tribes[newTribeID].unknownBool02 = 0;
                                                DAT_TribesState::instance.tribes[newTribeID].unknownBool01 = 1;
                                            } while (
                                                valueUnk < this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        }
                                        /*
                                          added by script: "I have alarming reports that lions are abroad in the
                                          land.   People are scared my Lord."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 8),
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                }
                                case SET_BANDITS:
                                    callResult = MACRO_CALL_MEMBER(
                                        Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                                    if (callResult) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventBanditsCountdown = 16;
                                        DAT_TroopValueState::instance.attackInfo.inv_count++;
                                        if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
                                            DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                                            DAT_TroopValueState::ptr)(
                                            DAT_TroopValueState::instance.attackInfo.inv_count, 0);
                                        DAT_TroopValueState::instance.attackInfo
                                            .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count]
                                            = 8;
                                        valueUnk = MACRO_CALL_MEMBER(
                                            Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                                            DAT_GameState::ptr)();
                                        newTribeID = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                            DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_MACEMEN,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y, 8,
                                            Map::Units::UT_E_MACE,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData + 1);
                                        MACRO_CALL_MEMBER(
                                            UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y);
                                        valueUnk = 0;
                                        if (0 < DAT_TribesState::instance.tribes[newTribeID].size) {
                                            do {
                                                scratchUnk = MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                    DAT_TribesState::ptr)(newTribeID, valueUnk);
                                                countUnk = DAT_TribesState::instance.tribes[newTribeID].size;
                                                valueUnk++;
                                                DAT_UnitsState::instance.units[scratchUnk].calculatedOwnerPlayerIndex
                                                    = 5;
                                                DAT_UnitsState::instance.units[scratchUnk].logicalState
                                                    = Map::Units::ULS_NORMAL;
                                            } while (valueUnk < countUnk);
                                        }
                                        /*
                                          added by script: "Bandits are operating near the castle Lordship."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 9),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent9VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_MAD_COWS:
                                    valueUnk = MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        Map::Buildings::BT_DAIRYFARM);
                                    if (valueUnk) {
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setRandomNumberOnCows,
                                            DAT_UnitsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::setDairyFarmCheeseCounter,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        /*
                                          added by script: "Our cows have been struck down by a strange malady,
                                          my lord."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 10),
                                            "", "Random_Events10.wav");
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)("",
                                            (char*)((int)(DAT_MissionAestheticsDefinedData::instance
                                                    .RandomEvent10VideoName)),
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_ARCHERS:
                                    callResult = MACRO_CALL_MEMBER(
                                        Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                                    if (callResult) {
                                        valueUnk = MACRO_CALL_MEMBER(
                                            Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                                            DAT_GameState::ptr)();
                                        scratchUnk = 0;
                                        newTribeID = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                            DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_ARCHERS,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y,
                                            (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                            Map::Units::UT_E_ARCHER,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        tribeID = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                            DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y,
                                            (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                            Map::Units::UT_E_MONK, 1);
                                        MACRO_CALL_MEMBER(
                                            UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                            DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y);
                                        DAT_TribesState::instance.tribes[newTribeID].pendingScatterMove = 0;
                                        DAT_TribesState::instance.tribes[tribeID].pendingScatterMove = 0;
                                        if (0 < DAT_TribesState::instance.tribes[newTribeID].size) {
                                            do {
                                                valueUnk = MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                    DAT_TribesState::ptr)(newTribeID, scratchUnk);
                                                countUnk = DAT_TribesState::instance.tribes[newTribeID].size;
                                                scratchUnk++;
                                                DAT_UnitsState::instance.units[valueUnk].calculatedOwnerPlayerIndex = 8;
                                                DAT_UnitsState::instance.units[valueUnk].logicalState
                                                    = Map::Units::ULS_NORMAL;
                                            } while (scratchUnk < countUnk);
                                        }
                                        valueUnk = 0;
                                        if (0 < DAT_TribesState::instance.tribes[tribeID].size) {
                                            do {
                                                scratchUnk = MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                    DAT_TribesState::ptr)(tribeID, valueUnk);
                                                DAT_UnitsState::instance.units[scratchUnk].calculatedOwnerPlayerIndex
                                                    = 8;
                                                DAT_UnitsState::instance.units[scratchUnk].logicalState
                                                    = Map::Units::ULS_NORMAL;
                                                valueUnk++;
                                            } while (valueUnk < DAT_TribesState::instance.tribes[tribeID].size);
                                        }
                                        valueUnk
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .id;
                                        if (0 < valueUnk) {
                                            eventBuildingType
                                                = DAT_BuildingsState::instance.buildings[valueUnk].buildingType;
                                            repeatDelay = 0;
                                            y1 = 0;
                                            if (eventBuildingType == Map::Buildings::BT_MANORHOUSE) {
                                                repeatDelay
                                                    = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].x
                                                    + 3;
                                                y1 = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].y + 8;
                                            } else if (eventBuildingType == Map::Buildings::BT_STONEKEEP) {
                                                repeatDelay
                                                    = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].x
                                                    + 3;
                                                y1 = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_STRONGHOLD) {
                                                repeatDelay
                                                    = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].x
                                                    + 3;
                                                y1 = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].y + 3;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFOUR) {
                                                repeatDelay
                                                    = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].x
                                                    + 4;
                                                y1 = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].y + 4;
                                            } else if (eventBuildingType == Map::Buildings::BT_KEEPFIVE) {
                                                repeatDelay
                                                    = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].x
                                                    + 5;
                                                y1 = (int)(short)DAT_BuildingsState::instance.buildings[valueUnk].y + 5;
                                            }
                                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction,
                                                DAT_TribesState::ptr)(
                                                newTribeID, repeatDelay, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction,
                                                DAT_TribesState::ptr)(
                                                tribeID, repeatDelay, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                        }
                                        /*
                                          added by script: "Some outlaws from the woods have returned to our
                                          cause, my   lord."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 11),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent11VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_MARRIAGE:
                                    DAT_GameState::instance.mapAndTime.unitLadyRelated = 1;
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .eventMarriageCountdown = 12;
                                    if (10000 < DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .popularity) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .popularity = 10000;
                                    }
                                    /*
                                      added by script: "The people rejoice at your forthcoming marriage, Sire."
                                     */
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 12),
                                        DAT_MissionAestheticsDefinedData::instance.RandomEvent12VideoName,
                                        "Random_Events12.wav");
                                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                                        Audio::SFX::SEID_CHAPEL_BELL);
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_JESTER:
                                    DAT_GameState::instance.mapAndTime.unitJesterRelated = 1;
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .eventJesterCountdown = 48;
                                    if (10000 < DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .popularity) {
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .popularity = 10000;
                                    }
                                    /*
                                      added by script: "A Jester has arrived at the castle Liege.  I have taken
                                      the liberty of offering him employment."
                                     */
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 13),
                                        DAT_MissionAestheticsDefinedData::instance.RandomEvent13VideoName,
                                        "Random_Events13.wav");
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_THEFT_FROM_GRANARY:
                                    if (DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .totalFood
                                        != 0) {
                                        MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::applyFoodLossPercentageToPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        /* added by script: "Thieves have stolen some food from our granary." */
                                        if (this->scenarioEvents[_eventIndex].data.scenario.actionData == 100) {
                                            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                DAT_VideoBikQueue::ptr)(
                                                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 16),
                                                DAT_MissionAestheticsDefinedData::instance.RandomEvent14VideoName,
                                                "general_message3.wav");
                                        } else {
                                            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                DAT_VideoBikQueue::ptr)(
                                                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 14),
                                                DAT_MissionAestheticsDefinedData::instance.RandomEvent14VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_FIRE:
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .eventFireCountdown = 8;
                                    MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::spreadFireRandomlyToBuildings,
                                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                    /* added by script: "There is fire in the castle and we have not built any wells
                                     * my Liege!" */
                                    if (MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            Map::Buildings::BT_WELL)) {
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                                            "general_warning16.wav");
                                    } else if (MACRO_CALL_MEMBER(
                                                   Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                                                   DAT_BuildingsState::ptr)(
                                                   DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                   Map::Buildings::BT_WATERPOT)) {
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 15),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                                            "general_warning16.wav");
                                    } else {
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 17),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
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
                                    if (repeatDelay >= 4) {
                                        repeatDelay += (int)SEC_RNG::instance.currentNumber2 % (repeatDelay / 4);
                                    }
                                    this->scenarioEvents[_eventIndex].header.year
                                        = DAT_GameState::instance.mapAndTime.year + repeatDelay / 12;
                                    this->scenarioEvents[_eventIndex].header.month
                                        = DAT_GameState::instance.mapAndTime.month + repeatDelay % 12;
                                    if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                        this->scenarioEvents[_eventIndex].header.year++;
                                        this->scenarioEvents[_eventIndex].header.month -= 12;
                                    }
                                    _eventIndex--;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_MISSION_SPECIAL:
                                    if (((DAT_GameCore::instance.gameMode_2 != Game::GM_CAMPAIGN_MISSION)
                                            && (this->scenarioEvents[_eventIndex].header.year == 1085))
                                        && (this->scenarioEvents[_eventIndex].header.month == 11)) {
                                        newTribeID = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                            DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_ARCHERS, 133, 278,
                                            (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                            Map::Units::UT_E_ARCHER, 20);
                                        countUnk = DAT_TribesState::instance.tribes[newTribeID].size;
                                        DAT_TribesState::instance.tribes[newTribeID].pendingScatterMove = 3;
                                        if (0 < countUnk) {
                                            valueUnk = 0;
                                            do {
                                                scratchUnk = valueUnk + 1;
                                                valueUnk = MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                    DAT_TribesState::ptr)(newTribeID, valueUnk);
                                                countUnk = DAT_TribesState::instance.tribes[newTribeID].size;
                                                DAT_UnitsState::instance.units[valueUnk].calculatedOwnerPlayerIndex = 6;
                                                valueUnk = scratchUnk;
                                            } while (scratchUnk < countUnk);
                                            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                            break;
                                        }
                                    }
                                    goto sortEvents;
                                case SET_AUTO_BINKS_OFF:
                                    DAT_GameCore::instance.section1076 = 1;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_AUTO_BINKS_ON:
                                    DAT_GameCore::instance.section1076 = 0;
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                case SET_TURN_OFF_REPEATING_INVASIONS:
                                    valueUnk = 0;
                                    if (0 < this->eventsCount) {
                                        do {
                                            if (this->scenarioEvents[valueUnk].header.tl_type == 1
                                                && this->scenarioEvents[valueUnk].data.invasion.repeatMonths != 0) {
                                                this->scenarioEvents[valueUnk].data.invasion.repeatMonths = 0;
                                                this->scenarioEvents[valueUnk].header.done = 1;
                                                this->scenarioEvents[valueUnk].header.year = 1181;
                                            }
                                            valueUnk++;
                                        } while (valueUnk < this->eventsCount);
                                    }
                                default:
                                // the event-type cases share the default's re-sort, as in the original
                                sortEvents:
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    break;
                                }
                                break;
                            case 2:
                                this->scenarioEvents[_eventIndex].header.done = 1;
                                break;
                            case 1:
                                /*
                                  Invasion
                                 */
                                DAT_GameState::instance.mapAndTime.field3171_0x27a8 = 0;
                                DAT_GameState::instance
                                    .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                    .aiHoldBackTicks = -200;
                                /*
                                  invasion. ?
                                 */
                                valueUnk
                                    = invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian];
                                if (invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian]
                                    == -1) {
                                    DAT_TroopValueState::instance.attackInfo.inv_count++;
                                    if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
                                        DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                                    }
                                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                                        DAT_TroopValueState::ptr)(DAT_TroopValueState::instance.attackInfo.inv_count,
                                        this->scenarioEvents[_eventIndex].data.invasion.messageMonth);
                                    invasionWaveSlot[this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian]
                                        = DAT_TroopValueState::instance.attackInfo.inv_count;
                                    savedInvasionCount = DAT_TroopValueState::instance.attackInfo.inv_count;
                                    valueUnk = DAT_TroopValueState::instance.attackInfo.inv_count;
                                }
                                DAT_TroopValueState::instance.attackInfo.inv_count = valueUnk;
                                DAT_TroopValueState::instance.attackInfo
                                    .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count]
                                    = (char)this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian + 2;
                                for (_subIndex = 0; _subIndex < 25; _subIndex++) {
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
                                        _unitSpawnTotalAdjustment = 10;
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
                                        _unitSpawnTotalAdjustment = 20;
                                        goto setInvasionAmplifier;
                                    case 18:
                                        _unitAIBehaviourTypeUnk = 27;
                                        _unitType = Map::Units::UT_A_SLINGER;
                                        _unitSpawnTotalAdjustment = 20;
                                        goto setInvasionAmplifier;
                                    case 19:
                                        _unitAIBehaviourTypeUnk = 28;
                                        _unitType = Map::Units::UT_A_ASSASSIN;
                                        _unitSpawnTotalAdjustment = 2;
                                        goto setInvasionAmplifier;
                                    case 20:
                                        _unitAIBehaviourTypeUnk = 29;
                                        _unitType = Map::Units::UT_A_HARCHER;
                                        break;
                                    case 21:
                                        _unitAIBehaviourTypeUnk = 30;
                                        _unitType = Map::Units::UT_A_SWORDSMAN;
                                        _unitSpawnTotalAdjustment = 8;
                                        goto setInvasionAmplifier;
                                    case 22:
                                        _unitAIBehaviourTypeUnk = 31;
                                        _unitType = Map::Units::UT_A_FIRETHROWER;
                                        _unitSpawnTotalAdjustment = 4;
                                        goto setInvasionAmplifier;
                                    case 23:
                                        _unitAIBehaviourTypeUnk = 24;
                                        _unitType = Map::Units::UT_S_FBALLISTA;
                                        break;
                                    default:
                                        goto setInvasionAmplifier;
                                    }
                                    _unitSpawnTotalAdjustment = 10;
                                // the unit-type cases share the amplifier setup, as in the original
                                setInvasionAmplifier:
                                    _invasionAmplifier = 100;
                                    switch (DAT_GameState::instance.mapAndTime.difficulty) {
                                    case 0:
                                        _invasionAmplifier = 50;
                                        break;
                                    case 2:
                                        _invasionAmplifier = 140;
                                        break;
                                    case 3:
                                        _invasionAmplifier = 200;
                                        break;
                                    }
                                    _amplifiedUnitTotalForUnitType = (_invasionAmplifier * valueUnk) / 100;
                                    conditionValueUnk = (char)_amplifiedUnitTotalForUnitType;
                                    if (_unitAIBehaviourTypeUnk == 22) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [0]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][0]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 23) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [1]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][1]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 19) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [2]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][2]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 20) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [3]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][3]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 21) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [4]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][4]
                                            + conditionValueUnk;
                                    } else if (_unitAIBehaviourTypeUnk == 24) {
                                        DAT_TroopValueState::instance.attackInfo
                                            .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count]
                                                                  [8]
                                            = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                  [DAT_TroopValueState::instance.attackInfo.inv_count][8]
                                            + conditionValueUnk;
                                    } else {
                                        _spawnUnitCount = _amplifiedUnitTotalForUnitType
                                            / (_amplifiedUnitTotalForUnitType / _unitSpawnTotalAdjustment + 1);
                                        while (0 < _amplifiedUnitTotalForUnitType) {
                                            if (_spawnUnitCount > _amplifiedUnitTotalForUnitType) {
                                                _spawnUnitCount = _amplifiedUnitTotalForUnitType;
                                            }
                                            valueUnk = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                            scratchUnk = invasionTribeCount[valueUnk];
                                            invasionTribeCount[valueUnk] = scratchUnk + 1;
                                            indexUnk = DAT_TroopValueState::instance.attackInfo
                                                           .unknownSignpostRelatedArray[DAT_TroopValueState::instance
                                                                   .attackInfo.inv_count];
                                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::spawnUnitsIntoNewTribe,
                                                DAT_TribesState::ptr)(scratchUnk, _unitAIBehaviourTypeUnk,
                                                DAT_GameState::instance.mapAndTime
                                                    .signpostsMapEdge[indexUnk][signpostIndexUnk]
                                                    .x,
                                                DAT_GameState::instance.mapAndTime
                                                    .signpostsMapEdge[indexUnk][signpostIndexUnk]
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
                                valueUnk = DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray
                                               [DAT_TroopValueState::instance.attackInfo.inv_count];
                                MACRO_CALL_MEMBER(UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                    DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].x,
                                    DAT_GameState::instance.mapAndTime.signpostEntryData[valueUnk].y);
                                DAT_TroopValueState::instance.attackInfo.inv_count = savedInvasionCount;
                                if ((!DAT_GameCore::instance.section1076)
                                    && (_crusaderOrArabian
                                        = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian,
                                        invasionVideoPlayed[_crusaderOrArabian] == 0)) {
                                    invasionVideoPlayed[_crusaderOrArabian] = 1;
                                    switch (_crusaderOrArabian) {
                                    case 0:
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)("", "sultan_nervous.bik", "infidel_attack.wav");
                                        break;
                                    case 1:
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            "", "good_soldier_nervous.bik", "arabian_attack.wav");
                                        break;
                                    }
                                    if ((DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                        && ((DAT_GameCore::instance.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                                            || (DAT_GameCore::instance.activeMenuTab.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)))) {
                                        MACRO_CALL_MEMBER(Game::GameCore_Func::swapBuildMenuTab, DAT_GameCore::ptr)();
                                        if (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                            == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER) {
                                            if (DAT_GameCore::instance.currentMenuViewType
                                                == UI::Enums::MVT_BUILD_MENU) {
                                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                    = UI::Enums::BASMTT_HUNTERSHUT;
                                            } else if (DAT_GameCore::instance.currentMenuViewType
                                                == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                                                DAT_GameCore::instance.landscapingmenuMenuTabToSwitchTo.buildMenuTab
                                                    = 231;
                                            }
                                        }
                                        MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                            (UI::Enums::MenuViewType)DAT_GameCore::instance.currentMenuViewType, 0);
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
                                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                    _eventIndex--;
                                }
                                break;
                            }
                        }
                        signpostIndexUnk = DAT_GameState::instance.mapAndTime.year;
                        valueUnk = DAT_GameState::instance.mapAndTime.month + 3;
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
                                DAT_GameState::instance.mapAndTime.field3171_0x27a8 = 1;
                                if (DAT_GameCore::instance.section1076 != 0) {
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
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        "good_arab_nervous.bik",
                                        (&DAT_MissionAestheticsDefinedData::instance.field_0xec)[numInGroup]);
                                    break;
                                case 1:
                                    MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                        DAT_VideoBikQueue::ptr)(
                                        MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                            DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_SANDS_OF_TIME, numInGroup),
                                        "good_soldier_nervous.bik",
                                        (&DAT_MissionAestheticsDefinedData::instance.field_0xec)[numInGroup]);
                                    break;
                                }
                                break;
                            }
                        }
                        if ((DAT_GameState::instance.gameTicksLoadBalancer == 151)
                            && (DAT_GameState::instance.mapAndTime.week == 3)) {
                            scratchUnk = DAT_GameState::instance.mapAndTime.month + 1;
                            valueUnk = DAT_GameState::instance.mapAndTime.year;
                            if (scratchUnk >= 12) {
                                scratchUnk -= 12;
                                valueUnk++;
                            }
                            for (indexUnk = 0; indexUnk < this->eventsCount; indexUnk++) {
                                if (valueUnk == this->scenarioEvents[indexUnk].header.year
                                    && scratchUnk == this->scenarioEvents[indexUnk].header.month) {
                                    switch (this->scenarioEvents[indexUnk].header.tl_type) {
                                    case 1:
                                        DAT_GameState::instance.mapAndTime.gameEventRelatedCountdown = 40;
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
