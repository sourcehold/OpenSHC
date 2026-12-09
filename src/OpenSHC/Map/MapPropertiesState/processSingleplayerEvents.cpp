#include "../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Commands/MappersEnum.hpp"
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
    using Commands::MappersEnum;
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
        int iVar1;
        byte(*pabVar2)[10];
        byte* pbVar3;
        byte bVar4;
        byte bVar5;
        UnitTypeShort UVar6;
        short sVar7;
        short sVar8;
        BuildingTypeShort BVar9;
        char* pcVar10;
        BOOLEnum BVar11;
        UnitTypeShort* pUVar12;
        BuildingTypeShort* pBVar13;
        dword tribeID;
        dword dVar14;
        ScenarioEventCondition* pSVar15;
        int _invasionAmplifier;
        InGameEventUnionVersion* pIVar16;
        char cVar17;
        int iVar18;
        int uVar19;
        int _unitSpawnTotalAdjustment;
        int iVar20;
        int numInGroup;
        InGameEventUnionVersion* psVar21;
        int _unitAIBehaviourTypeUnk;
        int iVar21;
        int iVar22;
        uint y1;
        UnitTypeInt _unitType;
        int bVar23;
        char* pcVar25;
        int local_a0;
        int _eventIndex;
        int _subIndex;
        int _spawnUnitCount;
        int local_88;
        int local_80;
        int _previousScenarioEventIndex;
        int invasionVideoPlayed[9];
        int signpostCount;
        int invasionWaveSlot[9];
        int invasionTribeCount[9];
        int _amplifiedUnitTotalForUnitType;
        int _crusaderOrArabian;
        int _repeatMonths;
        int _counter;
        int _scenarioEventType;
        int _eventType;
        int* _pConditionIsMet;
        local_88 = 0;
        signpostCount = DAT_GameState::instance.mapAndTime.signpostsMapEdgeDataCounter;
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
                MACRO_CALL(UI::Helpers_Func::UpdateTutorialStepAndProgress)();
            }
            if (DAT_GameCore::instance.section1095 != 1) {
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .playerDeathRelated
                    != 0) {
                    if (DAT_BinkControlState::instance.binkObjPtrArray[1] == (HBINK)0x0
                        && !DAT_VideoBikQueue::instance.storedMessages_0x924) {
                        DAT_GameState::instance.mapAndTime.unknownCountdown01
                            = DAT_GameState::instance.mapAndTime.unknownCountdown01 - 1;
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
                            MACRO_CALL(UI::MenuItems::General_Func::
                                    MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk)(0x16);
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
                                    DAT_MenuTextInputState::instance.DAT_MenuOptionsActionParameter = 0x2f;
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
                        this->SEC_Section1080 = this->SEC_Section1080 + -1;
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
                                && (iVar18 = *_pConditionIsMet + 1, *_pConditionIsMet = iVar18, 0x4b0 < iVar18)) {
                                *_pConditionIsMet = 0;
                            }
                            _pConditionIsMet = _pConditionIsMet + 1;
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
                        local_80 = DAT_TroopValueState::instance.attackInfo.inv_count;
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
                            && ((!DAT_GameState::instance.mapAndTime.week && (bVar23 = 0, 0 < this->eventsCount)))) {
                            _pConditionIsMet = &this->scenarioEvents[0].data.scenario.scenarioEventType;
                            iVar18 = this->eventsCount;
                            do {
                                if ((_pConditionIsMet[-3] == 3) && (*_pConditionIsMet == SET_FIRE)) {
                                    bVar23 = 1;
                                }
                                _pConditionIsMet = _pConditionIsMet + 0x39;
                                iVar18 = iVar18 + -1;
                            } while (iVar18);
                            if (bVar23) {
                                /*
                                  if a fire warning event
                                 */
                                for (iVar18 = 0; iVar18 < DAT_BuildingsState::instance.maxBuildingsCount; iVar18++) {
                                    if (DAT_BuildingsState::instance.buildings[iVar18].logicalState != 0
                                        && DAT_BuildingsState::instance.buildings[iVar18].owner
                                            == DAT_GameSynchronyState::instance.currentPlayerSlotID
                                        && (DAT_BuildingsState::instance.buildings[iVar18].buildingType
                                                == Map::Buildings::BT_WELL
                                            || DAT_BuildingsState::instance.buildings[iVar18].buildingType
                                                == Map::Buildings::BT_WATERPOT))
                                        goto LAB_004c3637;
                                }
                                /*
                                  "there are no wells in the castle my liege. should a fire break out, we are   int
                                  great danger."   added by script: "There are no wells in the castle my Liege.
                                  Should a fire   break out we would be in great danger."
                                 */
                                MACRO_CALL_MEMBER(
                                    Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                                    MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0x12),
                                    "ap_civil12.bik", "general_message3.wav");
                            }
                        }
                    LAB_004c3637:
                        _eventIndex = 0;
                        if (0 < this->eventsCount) {
                            do {
                                iVar18 = this->scenarioEvents[_eventIndex].header.year;
                                if ((DAT_GameState::instance.mapAndTime.year < iVar18)
                                    || ((DAT_GameState::instance.mapAndTime.year == iVar18
                                        && (DAT_GameState::instance.mapAndTime.month
                                            < this->scenarioEvents[_eventIndex].header.month))))
                                    break;
                                /*
                                  "next Event"
                                 */
                                if (this->scenarioEvents[_eventIndex].header.done != 0)
                                    goto LAB_004c5f28;
                                _eventType = this->scenarioEvents[_eventIndex].header.tl_type;
                                switch (_eventType) {
                                case 3:
                                    iVar18 = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                    if ((iVar18 == SET_WIN) || (iVar18 == SET_WIN_AND_MESSAGE)) {
                                        if (_previousScenarioEventIndex != -1) {
                                            this->scenarioEvents[_previousScenarioEventIndex].header.done = 1;
                                        }
                                        _previousScenarioEventIndex = _eventIndex;
                                    }
                                    local_a0 = 0;
                                    /*
                                      this is from invasion event code, ignore the meaning here
                                     */
                                    _counter = 0;
                                    for (_subIndex = 0; _subIndex < 40; _subIndex++) {
                                        /*
                                          this condition is empty? then move to next condition
                                         */
                                        if (this->scenarioEvents[_eventIndex]
                                                .data.scenario.conditions[_subIndex]
                                                .enabled
                                            == 0)
                                            continue;
                                        _counter = _counter + 1;
                                        /*
                                          Extra event info at: 0x0165f028
                                         */
                                        _pConditionIsMet
                                            = &this->SEC_EventsExtra[_eventIndex].conditionIsTrue[_subIndex];
                                        *_pConditionIsMet = 0;
                                        switch (_subIndex) {
                                        case 0:
                                            local_a0 = _counter;
                                            break;
                                        case 1:
                                            iVar22 = MACRO_CALL_MEMBER(
                                                Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            iVar18 = DAT_GameState::instance
                                                         .playerDataArray[DAT_GameSynchronyState::instance
                                                                 .currentPlayerSlotID]
                                                         .currentPopulation;
                                            if (iVar18 >= iVar22) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 2:
                                            iVar18 = DAT_GameState::instance
                                                         .playerDataArray[DAT_GameSynchronyState::instance
                                                                 .currentPlayerSlotID]
                                                         .lordKilledByPlayerID;
                                            if (!iVar18)
                                                break;
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 == '\0' || iVar18 == 10 || cVar17 + 1 == iVar18)
                                                goto LAB_004c3fcd;
                                        LAB_004c37cd:
                                            *_pConditionIsMet = 0;
                                            break;
                                        case 3:
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .playerRelatedFlag
                                                != 0) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 4:
                                            iVar22 = MACRO_CALL_MEMBER(
                                                Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            iVar18 = DAT_GameState::instance
                                                         .playerDataArray[DAT_GameSynchronyState::instance
                                                                 .currentPlayerSlotID]
                                                         .currentResources[0xf];
                                            if (iVar18 >= iVar22) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 5:
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 == 0) {
                                                iVar22 = DAT_GameState::instance
                                                             .playerDataArray[DAT_GameSynchronyState::instance
                                                                     .currentPlayerSlotID]
                                                             .currentResources[0xd]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0xc]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0xb]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[10];
                                                if (iVar22 >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            } else {
                                                iVar22 = (int)cVar17;
                                                if (iVar22 == 8) {
                                                    iVar22 = 7;
                                                }
                                                if (DAT_GameState::instance
                                                        .playerDataArray[DAT_GameSynchronyState::instance
                                                                .currentPlayerSlotID]
                                                        .currentResources[iVar22]
                                                    >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            }
                                            break;
                                        case 6:
                                        case 0x11:
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 == 0) {
                                                iVar22 = DAT_GameState::instance
                                                             .playerDataArray[DAT_GameSynchronyState::instance
                                                                     .currentPlayerSlotID]
                                                             .currentResources[0x18]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x17]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x16]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x15]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x14]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x13]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x12]
                                                    + DAT_GameState::instance
                                                          .playerDataArray[DAT_GameSynchronyState::instance
                                                                  .currentPlayerSlotID]
                                                          .currentResources[0x11];
                                                if (iVar22 >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            } else {
                                                iVar22 = (int)cVar17;
                                                if (iVar22 == 8) {
                                                    iVar22 = 7;
                                                }
                                                if (DAT_GameState::instance
                                                        .playerDataArray[DAT_GameSynchronyState::instance
                                                                .currentPlayerSlotID]
                                                        .currentResources[iVar22]
                                                    >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            }
                                            break;
                                        case 7:
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Map::MapPropertiesState_Func::getDifficultyMultipliedValue, this)(
                                                (int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value);
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 == 0) {
                                                iVar22 = DAT_GameState::instance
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
                                                          .currentResources[0xe];
                                                if (iVar22 >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            } else {
                                                iVar22 = (int)cVar17;
                                                if (iVar22 == 8) {
                                                    iVar22 = 7;
                                                }
                                                if (DAT_GameState::instance
                                                        .playerDataArray[DAT_GameSynchronyState::instance
                                                                .currentPlayerSlotID]
                                                        .currentResources[iVar22]
                                                    >= iVar18) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 0;
                                                }
                                            }
                                            break;
                                        LAB_004c3fcd:
                                            *_pConditionIsMet = 1;
                                            local_a0 = local_a0 + 1;
                                            break;
                                        case 0xf:
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                == 0) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                if (((DAT_GameCore::instance.gameMode_2 != Game::GM_BUILDERUnk)
                                                        || (DAT_MapPropertiesState::instance.SEC_U3_MapType2_1
                                                            != Map::MT_SIEGE))
                                                    || ((DAT_GameSynchronyState::instance.currentPlayerSlotID != 1
                                                        || (BVar11 = MACRO_CALL_MEMBER(
                                                                Map::Units::TroopValueState_Func::isAttackWaveComplete,
                                                                DAT_TroopValueState::ptr)(),
                                                            !BVar11))))
                                                    goto LAB_004c37cd;
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 8:
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                == 0) {
                                                _scenarioEventType
                                                    = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                                if (((_scenarioEventType == SET_WIN_AND_MESSAGE)
                                                        || (_scenarioEventType == SET_WIN))
                                                    || (_scenarioEventType == SET_MISSION_SPECIAL)) {
                                                    for (iVar18 = _eventIndex + 1; iVar18 < this->eventsCount;
                                                        iVar18++) {
                                                        if (this->scenarioEvents[iVar18].header.tl_type == 1
                                                            && this->scenarioEvents[iVar18].data.invasion.repeatMonths
                                                                == 0
                                                            && this->scenarioEvents[iVar18].header.done == 0)
                                                            goto switchD_004c3756_caseD_18;
                                                    }
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                } else {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
                                                }
                                            }
                                            break;
                                        case 9:
                                            BVar11 = MACRO_CALL_MEMBER(
                                                Game::GameStateStructures_Func::checkKeepEnclosed, DAT_GameState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                            if (BVar11) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 10:
                                            iVar18 = 0;
                                            if (DAT_UnitsState::instance.maxUnitCount < 2)
                                                goto LAB_004c3fcd;
                                            pUVar12 = &DAT_UnitsState::instance.units[1].unitType;
                                            iVar22 = DAT_UnitsState::instance.maxUnitCount - 1;
                                            do {
                                                if ((pUVar12[-1] == Map::Units::ULS_NORMAL)
                                                    && (*pUVar12 == Map::Units::UT_LIONSHWOLF)) {
                                                    iVar18 = iVar18 + 1;
                                                }
                                                pUVar12 = pUVar12 + 0x248;
                                                iVar22 = iVar22 + -1;
                                            } while (iVar22);
                                            if (iVar18)
                                                goto LAB_004c37cd;
                                            *_pConditionIsMet = 1;
                                            local_a0 = local_a0 + 1;
                                            break;
                                        case 0xb:
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .totalEnemyUnitsCount
                                                != 0) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 0xc:
                                            iVar18 = 0;
                                            for (iVar22 = 1; iVar22 < DAT_UnitsState::instance.maxUnitCount; iVar22++) {
                                                if (DAT_UnitsState::instance.units[iVar22].logicalState
                                                        == Map::Units::ULS_NORMAL
                                                    && DAT_UnitsState::instance.units[iVar22].owner
                                                        == DAT_GameSynchronyState::instance.currentPlayerSlotID
                                                    && DAT_UnitsState::instance.units[iVar22].isStalked == 0
                                                    && DAT_UnitsState::instance.units[iVar22].unknownTestAgainst0_2
                                                        == 0) {
                                                    UVar6 = DAT_UnitsState::instance.units[iVar22].unitType;
                                                    if (UVar6 != Map::Units::UT_E_LADDER
                                                        && (UVar6 != Map::Units::UT_E_ENGINEER
                                                            || DAT_UnitsState::instance.units[iVar22].resourceToDeposit
                                                                != 0)
                                                        && UVar6 != Map::Units::UT_S_TOWER
                                                        && UVar6 != Map::Units::UT_S_BATTERINGRAM
                                                        && UVar6 != Map::Units::UT_S_SHIELD
                                                        && UVar6 != Map::Units::UT_S_MANGONEL
                                                        && UVar6 != Map::Units::UT_S_BALLISTA
                                                        && UVar6 != Map::Units::UT_S_CATAPULT
                                                        && UVar6 != Map::Units::UT_S_FBALLISTA
                                                        && UVar6 != Map::Units::UT_S_TREBUCHET) {
                                                        iVar18 = iVar18 + 1;
                                                    }
                                                }
                                            }
                                            if (iVar18 == 0) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 0xd:
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 != '\0') {
                                                if (((byte)(cVar17 - 1U) <= 3)
                                                    && (DAT_GameState::instance.mapAndTime
                                                            .hitsDealtToPlayerArray[cVar17 + 1]
                                                        >= (int)this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[_subIndex]
                                                            .value)) {
                                                    DAT_GameState::instance.mapAndTime
                                                        .hitsDealtToPlayerArray[cVar17 + 1] = 0;
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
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
                                                    local_a0 = local_a0 + 1;
                                                }
                                            }
                                            break;
                                        case 0xe:
                                            cVar17 = this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .subType;
                                            if (cVar17 != '\0') {
                                                if (((byte)(cVar17 - 1U) <= 3)
                                                    && (DAT_GameState::instance.mapAndTime.emenyHitArray[cVar17 + 1]
                                                        >= (int)this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[_subIndex]
                                                            .value)) {
                                                    DAT_GameState::instance.mapAndTime.emenyHitArray[cVar17 + 1] = 0;
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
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
                                                    local_a0 = local_a0 + 1;
                                                }
                                            }
                                            break;
                                        case 0x14:
                                            sVar7 = DAT_GameState::instance
                                                        .playerDataArray[DAT_GameSynchronyState::instance
                                                                .currentPlayerSlotID]
                                                        .previousBlessedPeoplePercentage;
                                            sVar8 = this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[_subIndex]
                                                        .value;
                                            if (sVar7 >= sVar8) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 0x16:
                                            if (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .fearFactorLevel
                                                <= -(int)this->scenarioEvents[_eventIndex]
                                                    .data.scenario.conditions[_subIndex]
                                                    .value) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 0x17:
                                            iVar22 = (int)this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .value;
                                            iVar18 = DAT_GameState::instance
                                                         .playerDataArray[DAT_GameSynchronyState::instance
                                                                 .currentPlayerSlotID]
                                                         .fearFactorLevel;
                                            if (iVar18 >= iVar22) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 0x15:
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Game::GameStateStructures_Func::computeAleCoverage, DAT_GameState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                            iVar22 = (int)this->scenarioEvents[_eventIndex]
                                                         .data.scenario.conditions[_subIndex]
                                                         .value;
                                            if (iVar18 >= iVar22) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 0x27:
                                            if (local_a0 == _counter - 1) {
                                                MACRO_CALL(UI::DisplayElements_Func::
                                                        CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                                    UI::Enums::DEID_TIME_UNTIL_VICTORY, 1);
                                                if (!this->SEC_Section1081) {
                                                    this->SEC_Section1080 = this->scenarioEvents[_eventIndex]
                                                                                .data.scenario.conditions[0x27]
                                                                                .value
                                                        * 800;
                                                    this->SEC_Section1090 = this->SEC_Section1080;
                                                }
                                                this->SEC_Section1081 = 1;
                                                if (this->SEC_Section1080 <= 0) {
                                                    *_pConditionIsMet = 1;
                                                    local_a0 = local_a0 + 1;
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
                                        case 0x10:
                                            if (DAT_GameState::instance.mapAndTime.cathedralRelated1 == 1) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            }
                                            break;
                                        case 0x12:
                                            if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk) {
                                                break;
                                            }
                                            iVar18 = 0;
                                            for (iVar22 = 1; iVar22 < DAT_BuildingsState::instance.maxBuildingsCount;
                                                iVar22++) {
                                                if (DAT_BuildingsState::instance.buildings[iVar22].logicalState != 0
                                                    && DAT_BuildingsState::instance.buildings[iVar22].buildingType
                                                        == Map::Buildings::BT_DAIRYFARM
                                                    && DAT_BuildingsState::instance.buildings[iVar22]
                                                            .currentlyNeededEmployeeCount
                                                        == 0) {
                                                    iVar18 = iVar18 + 1;
                                                }
                                            }
                                            if (iVar18 >= 4) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        case 0x13:
                                            if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk) {
                                                break;
                                            }
                                            iVar18 = 0;
                                            for (iVar22 = 1; iVar22 < DAT_BuildingsState::instance.maxBuildingsCount;
                                                iVar22++) {
                                                if (DAT_BuildingsState::instance.buildings[iVar22].logicalState != 0
                                                    && DAT_BuildingsState::instance.buildings[iVar22].buildingType
                                                        == Map::Buildings::BT_INN
                                                    && DAT_BuildingsState::instance.buildings[iVar22]
                                                            .currentlyNeededEmployeeCount
                                                        == 0
                                                    && DAT_BuildingsState::instance.buildings[iVar22]
                                                            .flagonsOfAleOrCheeseOrReleaseDogs
                                                        > 0) {
                                                    iVar18 = iVar18 + 1;
                                                }
                                            }
                                            if (iVar18 >= 2) {
                                                *_pConditionIsMet = 1;
                                                local_a0 = local_a0 + 1;
                                            } else {
                                                *_pConditionIsMet = 0;
                                            }
                                            break;
                                        }
                                    switchD_004c3756_caseD_18:;
                                    }
                                    if (((this->scenarioEvents[_eventIndex].data.scenario.allOrAnyCondition != 0)
                                            || (!local_a0))
                                        && (local_a0 < _counter))
                                        goto LAB_004c5f28;
                                    iVar18 = this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType;
                                    this->scenarioEvents[_eventIndex].header.done = 1;
                                    DAT_GameState::instance.mapAndTime.scenarioEventTimers[iVar18] = 1;
                                    switch (this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType) {
                                    case SET_WIN_AND_MESSAGE:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerDeathRelated
                                            == 0) {
                                            for (iVar18 = _eventIndex + 1; iVar18 < this->eventsCount; iVar18++) {
                                                if (this->scenarioEvents[iVar18].header.tl_type == 3
                                                    && (this->scenarioEvents[iVar18].data.scenario.scenarioEventType
                                                            == SET_WIN
                                                        || this->scenarioEvents[iVar18].data.scenario.scenarioEventType
                                                            == SET_WIN_AND_MESSAGE)
                                                    && this->scenarioEvents[iVar18].header.year
                                                        <= DAT_GameState::instance.mapAndTime.year
                                                    && (DAT_GameState::instance.mapAndTime.year
                                                            != this->scenarioEvents[iVar18].header.year
                                                        || DAT_GameState::instance.mapAndTime.month
                                                            > this->scenarioEvents[iVar18].header.month))
                                                    goto switchD_004c382e_caseD_2;
                                            }
                                            this->scenarioEvents[_eventIndex].header.done = 0;
                                            this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType = SET_WIN;
                                            this->scenarioEvents[_eventIndex].header.year
                                                = DAT_GameState::instance.mapAndTime.year;
                                        LAB_004c4072:
                                            iVar22 = DAT_GameState::instance.mapAndTime.month + 1;
                                            this->scenarioEvents[_eventIndex].header.month = iVar22;
                                            if (iVar22 >= 12) {
                                                this->scenarioEvents[_eventIndex].header.year++;
                                                this->scenarioEvents[_eventIndex].header.month = iVar22 - 12;
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                                break;
                                            }
                                        }
                                        goto switchD_004c382e_caseD_2;
                                    case SET_WIN:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerDeathRelated
                                            == 0) {
                                            for (iVar18 = _eventIndex + 1; iVar18 < this->eventsCount; iVar18++) {
                                                if (this->scenarioEvents[iVar18].header.tl_type == 3
                                                    && (this->scenarioEvents[iVar18].data.scenario.scenarioEventType
                                                            == SET_WIN
                                                        || this->scenarioEvents[iVar18].data.scenario.scenarioEventType
                                                            == SET_WIN_AND_MESSAGE)
                                                    && this->scenarioEvents[iVar18].header.year
                                                        <= DAT_GameState::instance.mapAndTime.year
                                                    && (DAT_GameState::instance.mapAndTime.year
                                                            != this->scenarioEvents[iVar18].header.year
                                                        || DAT_GameState::instance.mapAndTime.month
                                                            > this->scenarioEvents[iVar18].header.month))
                                                    goto switchD_004c382e_caseD_2;
                                            }
                                            if (((DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION)
                                                    || (DAT_GameCore::instance.gameMode_2
                                                        == Game::GM_ECONOMIC_CAMPAIGN_SH1))
                                                || (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)) {
                                                DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .playerDeathRelated = 1;
                                                DAT_GameState::instance.mapAndTime.unknownCountdown01 = 0xf0;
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
                                                DAT_TileMapState::instance.currentMapperCommand
                                                    = Commands::M_MAPPER_NULL;
                                                if (0 < DAT_UnitsState::instance.totalUnitsInSelection) {
                                                    MACRO_CALL_MEMBER(
                                                        Map::Units::UnitsState_Func::deselectAllUnitsOneByOne,
                                                        DAT_UnitsState::ptr)();
                                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand,
                                                        DAT_UnitsState::ptr)();
                                                    MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState,
                                                        DAT_MouseState::ptr)();
                                                }
                                                this->field133_0x145d8 = 0;
                                                if (this->scenarioEvents[_eventIndex]
                                                        .data.scenario.conditions[1]
                                                        .enabled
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
                                                    && this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[6]
                                                            .enabled
                                                        == 0
                                                    && this->scenarioEvents[_eventIndex]
                                                            .data.scenario.conditions[7]
                                                            .enabled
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
                                        goto switchD_004c382e_caseD_2;
                                    case SET_LOSE_AND_MESSAGE:
                                        if (DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .playerDeathRelated
                                            == 0) {
                                            this->scenarioEvents[_eventIndex].header.done = 0;
                                            this->scenarioEvents[_eventIndex].data.scenario.scenarioEventType
                                                = SET_LOSE;
                                            this->scenarioEvents[_eventIndex].header.year
                                                = DAT_GameState::instance.mapAndTime.year;
                                            /*
                                              Structurally closer form, not used because it scores lower in reccmp:
                                              drop the LAB_004c4072 label and write the month + 1 block out again
                                              here instead of the goto (iVar22 = month + 1; header.month = iVar22;
                                              if (iVar22 >= 12) { header.year++; header.month = iVar22 - 12;
                                              sortEventsByDate(); break; }). The late tail merge then keeps the
                                              copy in SET_WIN_AND_MESSAGE as in the original, and `this` is
                                              reloaded from its stack slot before each call in the event cases as
                                              in the original. Structure: kind 0.963 -> 0.964, delta 77 -> 47;
                                              reccmp 74.7% -> 71.6% (normalized 72.2% -> 69.4%). What still differs
                                              with it: in the condition loop local_a0 takes ebx and `this` moves
                                              to edx, where the original keeps `this` in ebx and local_a0 on the
                                              stack.
                                             */
                                            goto LAB_004c4072;
                                        }
                                        goto switchD_004c382e_caseD_2;
                                    case SET_LOSE:
                                        if ((DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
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
                                            DAT_GameState::instance.mapAndTime.unknownCountdown01 = 0xf0;
                                            if ((DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)
                                                && (DAT_MapPropertiesState::instance.SEC_U3_MapType2_1
                                                    == Map::MT_SIEGE)) {
                                                DAT_GameState::instance.mapAndTime.unknownCountdown01 = 0x280;
                                            }
                                            MACRO_CALL(UI::DisplayElements_Func::
                                                    CheckDisplayElementByIDAndSetForUnlimitedDisplay)(
                                                UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 2);
                                            if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                                || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                                                    = DAT_GameCore::instance.tabTypeSiegeSubset;
                                                MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView,
                                                    DAT_GameCore::ptr)(UI::Enums::MVT_BUILD_MENU, 0);
                                            }
                                            DAT_TileMapState::instance.currentMapperCommand = Commands::M_MAPPER_NULL;
                                            if (0 < DAT_UnitsState::instance.totalUnitsInSelection) {
                                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne,
                                                    DAT_UnitsState::ptr)();
                                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand,
                                                    DAT_UnitsState::ptr)();
                                                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState,
                                                    DAT_MouseState::ptr)();
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                                break;
                                            }
                                        }
                                        goto switchD_004c382e_caseD_2;
                                    case SET_LION_SLEEPS:
                                        MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::flagTribesOfType, DAT_TribesState::ptr)(0xe);
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_LION_AWAKES:
                                        iVar18 = this->scenarioEvents[_eventIndex].data.scenario.actionData;
                                        if (!iVar18) {
                                            iVar18 = 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::consumeFlaggedTribesOfType,
                                            DAT_TribesState::ptr)(0xe, iVar18);
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_TRAVELING_FAIR:
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            (int)((int)(SEC_RNG::instance.currentNumber2 % 9)),
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .xEntry
                                                * 8,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .yEntry
                                                * 8,
                                            (int)((int)((
                                                uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .tileEntry])),
                                            Map::Units::UT_JUGGLER);
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            (SEC_RNG::instance.currentNumber2 >> 3) % 9,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .xEntry
                                                * 8,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .yEntry
                                                * 8,
                                            (UnitType)((int)((
                                                uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .tileEntry])),
                                            Map::Units::UT_JUGGLER);
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            (SEC_RNG::instance.currentNumber2 >> 6) % 9,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .xEntry
                                                * 8,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .yEntry
                                                * 8,
                                            (UnitType)((int)((
                                                uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .tileEntry])),
                                            Map::Units::UT_JUGGLER);
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            (SEC_RNG::instance.currentNumber2 >> 9) % 9,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .xEntry
                                                * 8,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .yEntry
                                                * 8,
                                            (UnitType)((int)((
                                                uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .tileEntry])),
                                            Map::Units::UT_FIREEATER);
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            (SEC_RNG::instance.currentNumber2 >> 0xc) % 9,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .xEntry
                                                * 8,
                                            DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                    .yEntry
                                                * 8,
                                            (UnitType)((int)((
                                                uint)DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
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
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::setupMercenaryPostCampgroundPositions,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::triggerStoneTowerDeathForPlayer,
                                            DAT_UnitsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::countPlayerResources,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID);
                                        DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                            = UI::Enums::BASMTT_HUNTERSHUT;
                                        DAT_GameCore::instance.secondaryActiveMenuTabToSwitchTo.tabType
                                            = UI::Enums::BASMTT_HUNTERSHUT;
                                        DAT_GameCore::instance.tabTypeSiegeSubset = UI::Enums::BMTT_CASTLE;
                                        if (((DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_BUILD_MENU)
                                                && ((DAT_GameCore::instance.activeMenuTab.tabType
                                                        != UI::Enums::BASMTT_STOCKS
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
                                        iVar22 = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                                        iVar18
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                  .lordID;
                                        if ((!iVar18)
                                            || (DAT_GameState::instance
                                                    .playerDataArray[DAT_GameSynchronyState::instance
                                                            .currentPlayerSlotID]
                                                    .lordUID
                                                == DAT_UnitsState::instance.units[iVar18].uid))
                                            goto switchD_004c382e_caseD_2;
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .lordID = 0;
                                        DAT_GameState::instance.playerDataArray[iVar22].lordUID = 0;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_CROSSBOW_AVAILABLE:
                                        DAT_GameCore::instance.xbowProducible_logic = 1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_PLAGUE:
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventPlagueCountdown = 0x18;
                                        iVar22
                                            = DAT_GameState::instance
                                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                  .popularity;
                                        if (6000 < iVar22) {
                                            DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .popularity = (iVar22 + -6000) / 2 + 6000;
                                        }
                                        MACRO_CALL_MEMBER(Game::GameStateStructures_Func::
                                                              spawnPoisonCloudsAtRandomStorageOrArmyBuilding,
                                            DAT_GameState::ptr)(
                                            iVar18, this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        /*
                                          added by script: "Plague has descended on our castle your lordship."
                                         */
                                        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                            DAT_VideoBikQueue::ptr)(
                                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 2),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent2VideoName,
                                            "Random_Events2.wav");
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_WHEAT_DISEASE:
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            Map::Buildings::BT_WHEATFARM);
                                        if (iVar18) {
                                            MACRO_CALL_MEMBER(
                                                Map::Buildings::BuildingsState_Func::harmWheatFarmsOfPlayer,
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_HOPS_WEEVIL:
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            Map::Buildings::BT_HOPFARM);
                                        if (iVar18) {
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_APPLE_BLIGHT:
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            Map::Buildings::BT_APPLEFARM);
                                        if (iVar18) {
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
                                                (char*)((int)(DAT_MissionAestheticsDefinedData::instance
                                                        .RandomEvent5VideoName)),
                                                "");
                                        }
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_RABBIT_EXPLOSION:
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::hasAvailableSpawnSlotForWildlifeOrMercs,
                                            DAT_TribesState::ptr)();
                                        if ((iVar18)
                                            && ((iVar18 = MACRO_CALL_MEMBER(
                                                     Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                                     DAT_BuildingsState::ptr)(
                                                     DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                     Map::Buildings::BT_HOPFARM),
                                                iVar18 != 0
                                                    || (iVar18 = MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::
                                                                                       findBuildingOfTypeForPlayer,
                                                            DAT_BuildingsState::ptr)(
                                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                            Map::Buildings::BT_WHEATFARM),
                                                        iVar18 != 0)))) {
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_LION_ATTACK: {
                                        uint uStack_7c;
                                        uint uStack_78;
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                                            DAT_TribesState::ptr)(&uStack_78, &uStack_7c);
                                        if ((iVar18)
                                            && (BVar11
                                                = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                                                    DAT_ViewportRenderState::ptr)(uStack_78, uStack_7c),
                                                iVar18 = DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                BVar11)) {
                                            DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .eventLionsCountdown = 0xc;
                                            iVar22 = DAT_GameState::instance.playerDataArray[iVar18].popularity;
                                            if (6000 < iVar22) {
                                                DAT_GameState::instance.playerDataArray[iVar18].popularity
                                                    = (iVar22 + -6000) / 2 + 6000;
                                            }
                                            iVar18 = 0;
                                            if (0 < this->scenarioEvents[_eventIndex].data.scenario.actionData) {
                                                do {
                                                    MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                                                        DAT_TribesState::ptr)(&uStack_78, &uStack_7c);
                                                    dVar14
                                                        = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createAnimal,
                                                            DAT_TribesState::ptr)(Commands::M_MAPPER_LION, uStack_78,
                                                            uStack_7c,
                                                            (int)((int)((uint)
                                                                * (byte*)(DAT_ViewportRenderState::instance
                                                                              .translationMatrix[uStack_7c]
                                                                              .addXgetTile
                                                                    + 0x1d32c38 + uStack_78))));
                                                    MACRO_CALL_MEMBER(UI::MinimapViewState_Func::setSpawnMoment,
                                                        DAT_MinimapViewState::ptr)(uStack_78, (int)((int)(uStack_7c)));
                                                    iVar18 = iVar18 + 1;
                                                    DAT_TribesState::instance.tribes[dVar14].unknownBool02 = 0;
                                                    DAT_TribesState::instance.tribes[dVar14].unknownBool01 = 1;
                                                } while (iVar18
                                                    < this->scenarioEvents[_eventIndex].data.scenario.actionData);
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    }
                                    case SET_BANDITS:
                                        BVar11 = MACRO_CALL_MEMBER(
                                            Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                                        if (BVar11) {
                                            DAT_GameState::instance
                                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                .eventBanditsCountdown = 0x10;
                                            DAT_TroopValueState::instance.attackInfo.inv_count
                                                = DAT_TroopValueState::instance.attackInfo.inv_count + 1;
                                            if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
                                                DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                                            }
                                            MACRO_CALL_MEMBER(
                                                Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                                                DAT_TroopValueState::ptr)(
                                                DAT_TroopValueState::instance.attackInfo.inv_count, 0);
                                            DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray
                                                [DAT_TroopValueState::instance.attackInfo.inv_count] = 8;
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                                                DAT_GameState::ptr)();
                                            dVar14 = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                                DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_MACEMEN,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y, 8,
                                                Map::Units::UT_E_MACE,
                                                this->scenarioEvents[_eventIndex].data.scenario.actionData + 1);
                                            MACRO_CALL_MEMBER(
                                                UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y);
                                            iVar18 = 0;
                                            if (0 < DAT_TribesState::instance.tribes[dVar14].size) {
                                                do {
                                                    iVar22 = MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                        DAT_TribesState::ptr)(dVar14, iVar18);
                                                    sVar7 = DAT_TribesState::instance.tribes[dVar14].size;
                                                    iVar18 = iVar18 + 1;
                                                    DAT_UnitsState::instance.units[iVar22].calculatedOwnerPlayerIndex
                                                        = 5;
                                                    DAT_UnitsState::instance.units[iVar22].logicalState
                                                        = Map::Units::ULS_NORMAL;
                                                } while (iVar18 < sVar7);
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_MAD_COWS:
                                        iVar18 = MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            Map::Buildings::BT_DAIRYFARM);
                                        if (iVar18) {
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setRandomNumberOnCows,
                                                DAT_UnitsState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID);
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
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_ARCHERS:
                                        BVar11 = MACRO_CALL_MEMBER(
                                            Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                                        if (BVar11) {
                                            iVar18 = MACRO_CALL_MEMBER(
                                                Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                                                DAT_GameState::ptr)();
                                            iVar22 = 0;
                                            dVar14 = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                                DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_ARCHERS,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y,
                                                (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                                Map::Units::UT_E_ARCHER,
                                                this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                            tribeID = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                                DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y,
                                                (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                                Map::Units::UT_E_MONK, 1);
                                            MACRO_CALL_MEMBER(
                                                UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                                DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y);
                                            DAT_TribesState::instance.tribes[dVar14].pendingScatterMove = 0;
                                            DAT_TribesState::instance.tribes[tribeID].pendingScatterMove = 0;
                                            if (0 < DAT_TribesState::instance.tribes[dVar14].size) {
                                                do {
                                                    iVar18 = MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                        DAT_TribesState::ptr)(dVar14, iVar22);
                                                    sVar7 = DAT_TribesState::instance.tribes[dVar14].size;
                                                    iVar22 = iVar22 + 1;
                                                    DAT_UnitsState::instance.units[iVar18].calculatedOwnerPlayerIndex
                                                        = 8;
                                                    DAT_UnitsState::instance.units[iVar18].logicalState
                                                        = Map::Units::ULS_NORMAL;
                                                } while (iVar22 < sVar7);
                                            }
                                            iVar18 = 0;
                                            if (0 < DAT_TribesState::instance.tribes[tribeID].size) {
                                                do {
                                                    iVar22 = MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                        DAT_TribesState::ptr)(tribeID, iVar18);
                                                    DAT_UnitsState::instance.units[iVar22].calculatedOwnerPlayerIndex
                                                        = 8;
                                                    DAT_UnitsState::instance.units[iVar22].logicalState
                                                        = Map::Units::ULS_NORMAL;
                                                    iVar18 = iVar18 + 1;
                                                } while (iVar18 < DAT_TribesState::instance.tribes[tribeID].size);
                                            }
                                            iVar18 = DAT_GameState::instance
                                                         .playerDataArray[DAT_GameSynchronyState::instance
                                                                 .currentPlayerSlotID]
                                                         .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                         .id;
                                            if (0 < iVar18) {
                                                BVar9 = DAT_BuildingsState::instance.buildings[iVar18].buildingType;
                                                uVar19 = 0;
                                                y1 = 0;
                                                if (BVar9 == Map::Buildings::BT_MANORHOUSE) {
                                                    uVar19
                                                        = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].x
                                                        + 3;
                                                    y1 = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].y
                                                        + 8;
                                                } else if (BVar9 == Map::Buildings::BT_STONEKEEP) {
                                                    uVar19
                                                        = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].x
                                                        + 3;
                                                    y1 = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].y
                                                        + 3;
                                                } else if (BVar9 == Map::Buildings::BT_STRONGHOLD) {
                                                    uVar19
                                                        = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].x
                                                        + 3;
                                                    y1 = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].y
                                                        + 3;
                                                } else if (BVar9 == Map::Buildings::BT_KEEPFOUR) {
                                                    uVar19
                                                        = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].x
                                                        + 4;
                                                    y1 = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].y
                                                        + 4;
                                                } else if (BVar9 == Map::Buildings::BT_KEEPFIVE) {
                                                    uVar19
                                                        = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].x
                                                        + 5;
                                                    y1 = (int)(short)DAT_BuildingsState::instance.buildings[iVar18].y
                                                        + 5;
                                                }
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::giveTribeMoveInstruction,
                                                    DAT_TribesState::ptr)(
                                                    dVar14, uVar19, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::giveTribeMoveInstruction,
                                                    DAT_TribesState::ptr)(
                                                    tribeID, uVar19, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                            }
                                            /*
                                              added by script: "Some outlaws from the woods have returned to our
                                              cause, my   lord."
                                             */
                                            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                DAT_VideoBikQueue::ptr)(
                                                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xb),
                                                DAT_MissionAestheticsDefinedData::instance.RandomEvent11VideoName,
                                                "Random_Events11.wav");
                                        }
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_MARRIAGE:
                                        DAT_GameState::instance.mapAndTime.unitLadyRelated = 1;
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventMarriageCountdown = 0xc;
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
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xc),
                                            DAT_MissionAestheticsDefinedData::instance.RandomEvent12VideoName,
                                            "Random_Events12.wav");
                                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::setUpSFXToPlayUnk,
                                            DAT_SFXState::ptr)(Audio::SFX::SEID_CHAPEL_BELL);
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_JESTER:
                                        DAT_GameState::instance.mapAndTime.unitJesterRelated = 1;
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventJesterCountdown = 0x30;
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
                                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xd),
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
                                                MACRO_CALL_MEMBER(
                                                    Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                    DAT_VideoBikQueue::ptr)(
                                                    MACRO_CALL_MEMBER(
                                                        Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0x10),
                                                    DAT_MissionAestheticsDefinedData::instance.RandomEvent14VideoName,
                                                    "general_message3.wav");
                                            } else {
                                                MACRO_CALL_MEMBER(
                                                    Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                    DAT_VideoBikQueue::ptr)(
                                                    MACRO_CALL_MEMBER(
                                                        Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xe),
                                                    DAT_MissionAestheticsDefinedData::instance.RandomEvent14VideoName,
                                                    "general_message3.wav");
                                            }
                                        }
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_FIRE:
                                        DAT_GameState::instance
                                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                            .eventFireCountdown = 8;
                                        MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::spreadFireRandomlyToBuildings,
                                            DAT_BuildingsState::ptr)(
                                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                            this->scenarioEvents[_eventIndex].data.scenario.actionData);
                                        /* added by script: "There is fire in the castle and we have not built any wells
                                         * my Liege!" */
                                        if (MACRO_CALL_MEMBER(
                                                Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                                                DAT_BuildingsState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                Map::Buildings::BT_WELL)) {
                                            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                DAT_VideoBikQueue::ptr)(
                                                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xf),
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
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0xf),
                                                DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                                                "general_warning16.wav");
                                        } else {
                                            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik,
                                                DAT_VideoBikQueue::ptr)(
                                                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                                    DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_ACTION, 0x11),
                                                DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                                                "general_warning16.wav");
                                        }
                                        bVar4 = this->scenarioEvents[_eventIndex].data.scenario.repeat;
                                        if ((!bVar4)
                                            || (bVar5 = this->scenarioEvents[_eventIndex].data.scenario.repeatMonths,
                                                bVar5 == 1))
                                            goto switchD_004c382e_caseD_2;
                                        if (bVar5 != 10) {
                                            this->scenarioEvents[_eventIndex].data.scenario.repeatMonths = bVar5 - 1;
                                        }
                                        uVar19 = bVar4;
                                        this->scenarioEvents[_eventIndex].header.done = 0;
                                        if (uVar19 >= 4) {
                                            uVar19 = uVar19 + (int)SEC_RNG::instance.currentNumber2 % (uVar19 / 4);
                                        }
                                        this->scenarioEvents[_eventIndex].header.year
                                            = DAT_GameState::instance.mapAndTime.year + uVar19 / 0xc;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = DAT_GameState::instance.mapAndTime.month + uVar19 % 12;
                                        if (this->scenarioEvents[_eventIndex].header.month >= 12) {
                                            this->scenarioEvents[_eventIndex].header.year++;
                                            this->scenarioEvents[_eventIndex].header.month
                                                = this->scenarioEvents[_eventIndex].header.month - 12;
                                        }
                                        _eventIndex = _eventIndex + -1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_MISSION_SPECIAL:
                                        if (((DAT_GameCore::instance.gameMode_2 != Game::GM_CAMPAIGN_MISSION)
                                                && (this->scenarioEvents[_eventIndex].header.year == 0x43d))
                                            && (this->scenarioEvents[_eventIndex].header.month == 0xb)) {
                                            dVar14 = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                                DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_ARCHERS, 0x85, 0x116,
                                                (int)((int)(DAT_GameSynchronyState::instance.currentPlayerSlotID)),
                                                Map::Units::UT_E_ARCHER, 0x14);
                                            sVar7 = DAT_TribesState::instance.tribes[dVar14].size;
                                            DAT_TribesState::instance.tribes[dVar14].pendingScatterMove = 3;
                                            if (0 < sVar7) {
                                                iVar18 = 0;
                                                do {
                                                    iVar22 = iVar18 + 1;
                                                    iVar18 = MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                                        DAT_TribesState::ptr)(dVar14, iVar18);
                                                    sVar7 = DAT_TribesState::instance.tribes[dVar14].size;
                                                    DAT_UnitsState::instance.units[iVar18].calculatedOwnerPlayerIndex
                                                        = 6;
                                                    iVar18 = iVar22;
                                                } while (iVar22 < sVar7);
                                                MACRO_CALL_MEMBER(
                                                    Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                                break;
                                            }
                                        }
                                        goto switchD_004c382e_caseD_2;
                                    case SET_AUTO_BINKS_OFF:
                                        DAT_GameCore::instance.section1076 = 1;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_AUTO_BINKS_ON:
                                        DAT_GameCore::instance.section1076 = 0;
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        break;
                                    case SET_TURN_OFF_REPEATING_INVASIONS:
                                        iVar18 = 0;
                                        if (0 < this->eventsCount) {
                                            do {
                                                if (this->scenarioEvents[iVar18].header.tl_type == 1
                                                    && this->scenarioEvents[iVar18].data.invasion.repeatMonths != 0) {
                                                    this->scenarioEvents[iVar18].data.invasion.repeatMonths = 0;
                                                    this->scenarioEvents[iVar18].header.done = 1;
                                                    this->scenarioEvents[iVar18].header.year = 1181;
                                                }
                                                iVar18 = iVar18 + 1;
                                            } while (iVar18 < this->eventsCount);
                                        }
                                    default:
                                    switchD_004c382e_caseD_2:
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
                                    iVar18 = invasionWaveSlot[this->scenarioEvents[_eventIndex]
                                            .data.invasion.crusaderArabian];
                                    if (invasionWaveSlot[this->scenarioEvents[_eventIndex]
                                                .data.invasion.crusaderArabian]
                                        == -1) {
                                        DAT_TroopValueState::instance.attackInfo.inv_count
                                            = DAT_TroopValueState::instance.attackInfo.inv_count + 1;
                                        if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
                                            DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                                            DAT_TroopValueState::ptr)(
                                            DAT_TroopValueState::instance.attackInfo.inv_count,
                                            this->scenarioEvents[_eventIndex].data.invasion.messageMonth);
                                        invasionWaveSlot[this->scenarioEvents[_eventIndex]
                                                .data.invasion.crusaderArabian]
                                            = DAT_TroopValueState::instance.attackInfo.inv_count;
                                        local_80 = DAT_TroopValueState::instance.attackInfo.inv_count;
                                        iVar18 = DAT_TroopValueState::instance.attackInfo.inv_count;
                                    }
                                    DAT_TroopValueState::instance.attackInfo.inv_count = iVar18;
                                    DAT_TroopValueState::instance.attackInfo
                                        .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count]
                                        = (char)this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian + 2;
                                    _subIndex = 0;
                                    do {
                                        /*
                                          if invasion.units[index] == 0 then index += 1 (break when not index <
                                          0x19)
                                         */
                                        iVar18 = this->scenarioEvents[_eventIndex]
                                                     .data.invasion.unitCountsPerUnitType[_subIndex];
                                        if (!iVar18)
                                            goto LAB_004c5db4;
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
                                            goto switchD_004c5b0c_default;
                                        case 7:
                                            _unitAIBehaviourTypeUnk = 4;
                                            _unitType = Map::Units::UT_E_LADDER;
                                            break;
                                        case 8:
                                            _unitAIBehaviourTypeUnk = 0xb;
                                            _unitType = Map::Units::UT_E_ENGINEER;
                                            break;
                                        case 9:
                                            _unitAIBehaviourTypeUnk = 0x16;
                                            _unitType = Map::Units::UT_S_CATAPULT;
                                            break;
                                        case 10:
                                            _unitAIBehaviourTypeUnk = 0x17;
                                            _unitType = Map::Units::UT_S_TREBUCHET;
                                            break;
                                        case 0xb:
                                            _unitAIBehaviourTypeUnk = 0x13;
                                            _unitType = Map::Units::UT_S_BATTERINGRAM;
                                            break;
                                        case 0xc:
                                            _unitAIBehaviourTypeUnk = 0x14;
                                            _unitType = Map::Units::UT_S_TOWER;
                                            break;
                                        case 0xd:
                                            _unitAIBehaviourTypeUnk = 0x15;
                                            _unitType = Map::Units::UT_S_SHIELD;
                                            break;
                                        case 0xe:
                                            _unitAIBehaviourTypeUnk = 0xc;
                                            _unitType = Map::Units::UT_E_MONK;
                                            break;
                                        case 0xf:
                                            _unitAIBehaviourTypeUnk = 2;
                                            _unitType = Map::Units::UT_TUNNELER;
                                            break;
                                        case 0x10:
                                            _unitAIBehaviourTypeUnk = 0x19;
                                            _unitType = Map::Units::UT_A_ARCHER;
                                            break;
                                        case 0x11:
                                            _unitAIBehaviourTypeUnk = 0x1a;
                                            _unitType = Map::Units::UT_A_SLAVE;
                                            _unitSpawnTotalAdjustment = 0x14;
                                            goto switchD_004c5b0c_default;
                                        case 0x12:
                                            _unitAIBehaviourTypeUnk = 0x1b;
                                            _unitType = Map::Units::UT_A_SLINGER;
                                            _unitSpawnTotalAdjustment = 0x14;
                                            goto switchD_004c5b0c_default;
                                        case 0x13:
                                            _unitAIBehaviourTypeUnk = 0x1c;
                                            _unitType = Map::Units::UT_A_ASSASSIN;
                                            _unitSpawnTotalAdjustment = 2;
                                            goto switchD_004c5b0c_default;
                                        case 0x14:
                                            _unitAIBehaviourTypeUnk = 0x1d;
                                            _unitType = Map::Units::UT_A_HARCHER;
                                            break;
                                        case 0x15:
                                            _unitAIBehaviourTypeUnk = 0x1e;
                                            _unitType = Map::Units::UT_A_SWORDSMAN;
                                            _unitSpawnTotalAdjustment = 8;
                                            goto switchD_004c5b0c_default;
                                        case 0x16:
                                            _unitAIBehaviourTypeUnk = 0x1f;
                                            _unitType = Map::Units::UT_A_FIRETHROWER;
                                            _unitSpawnTotalAdjustment = 4;
                                            goto switchD_004c5b0c_default;
                                        case 0x17:
                                            _unitAIBehaviourTypeUnk = 0x18;
                                            _unitType = Map::Units::UT_S_FBALLISTA;
                                            break;
                                        default:
                                            goto switchD_004c5b0c_default;
                                        }
                                        _unitSpawnTotalAdjustment = 10;
                                    switchD_004c5b0c_default:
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
                                        _amplifiedUnitTotalForUnitType = (_invasionAmplifier * iVar18) / 100;
                                        cVar17 = (char)_amplifiedUnitTotalForUnitType;
                                        if (_unitAIBehaviourTypeUnk == 0x16) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][0]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][0]
                                                + cVar17;
                                        } else if (_unitAIBehaviourTypeUnk == 0x17) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][1]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][1]
                                                + cVar17;
                                        } else if (_unitAIBehaviourTypeUnk == 0x13) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][2]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][2]
                                                + cVar17;
                                        } else if (_unitAIBehaviourTypeUnk == 0x14) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][3]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][3]
                                                + cVar17;
                                        } else if (_unitAIBehaviourTypeUnk == 0x15) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][4]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][4]
                                                + cVar17;
                                        } else if (_unitAIBehaviourTypeUnk == 0x18) {
                                            DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                [DAT_TroopValueState::instance.attackInfo.inv_count][8]
                                                = DAT_TroopValueState::instance.attackInfo.someSinglePlayerScore
                                                      [DAT_TroopValueState::instance.attackInfo.inv_count][8]
                                                + cVar17;
                                        } else {
                                            _spawnUnitCount = _amplifiedUnitTotalForUnitType
                                                / (_amplifiedUnitTotalForUnitType / _unitSpawnTotalAdjustment + 1);
                                            while (0 < _amplifiedUnitTotalForUnitType) {
                                                if (_spawnUnitCount > _amplifiedUnitTotalForUnitType) {
                                                    _spawnUnitCount = _amplifiedUnitTotalForUnitType;
                                                }
                                                iVar18
                                                    = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                                iVar22 = invasionTribeCount[iVar18];
                                                invasionTribeCount[iVar18] = iVar22 + 1;
                                                iVar21 = DAT_TroopValueState::instance.attackInfo
                                                             .unknownSignpostRelatedArray[DAT_TroopValueState::instance
                                                                     .attackInfo.inv_count];
                                                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::spawnUnitsIntoNewTribe,
                                                    DAT_TribesState::ptr)(iVar22, _unitAIBehaviourTypeUnk,
                                                    DAT_GameState::instance.mapAndTime
                                                        .signpostsMapEdge[iVar21][local_88]
                                                        .x,
                                                    DAT_GameState::instance.mapAndTime
                                                        .signpostsMapEdge[iVar21][local_88]
                                                        .y,
                                                    iVar18 + 2, (UnitType)((int)(_unitType)), ((UnitType)0),
                                                    _spawnUnitCount, 0);
                                                local_88 = local_88 + 1;
                                                _amplifiedUnitTotalForUnitType
                                                    = _amplifiedUnitTotalForUnitType - _spawnUnitCount;
                                                if (local_88 >= signpostCount) {
                                                    local_88 = 0;
                                                }
                                            }
                                        }
                                    LAB_004c5db4:
                                        _subIndex = _subIndex + 1;
                                    } while (_subIndex < 0x19);
                                    iVar18 = DAT_TroopValueState::instance.attackInfo.unknownSignpostRelatedArray
                                                 [DAT_TroopValueState::instance.attackInfo.inv_count];
                                    MACRO_CALL_MEMBER(
                                        UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                                        DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].x,
                                        DAT_GameState::instance.mapAndTime.signpostEntryData[iVar18].y);
                                    DAT_TroopValueState::instance.attackInfo.inv_count = local_80;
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
                                            MACRO_CALL_MEMBER(
                                                Game::GameCore_Func::swapBuildMenuTab, DAT_GameCore::ptr)();
                                            if (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER) {
                                                if (DAT_GameCore::instance.currentMenuViewType
                                                    == UI::Enums::MVT_BUILD_MENU) {
                                                    DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                                        = UI::Enums::BASMTT_HUNTERSHUT;
                                                } else if (DAT_GameCore::instance.currentMenuViewType
                                                    == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                                                    DAT_GameCore::instance.landscapingmenuMenuTabToSwitchTo.buildMenuTab
                                                        = 0xe7;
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
                                        this->scenarioEvents[_eventIndex].header.year
                                            = this->scenarioEvents[_eventIndex].header.year + _repeatMonths / 0xc;
                                        iVar18 = this->scenarioEvents[_eventIndex].header.year;
                                        this->scenarioEvents[_eventIndex].header.month
                                            = this->scenarioEvents[_eventIndex].header.month + _repeatMonths % 0xc;
                                        iVar22 = this->scenarioEvents[_eventIndex].header.month;
                                        this->scenarioEvents[_eventIndex].header.pre_done = 0;
                                        if (iVar22 >= 12) {
                                            this->scenarioEvents[_eventIndex].header.month = iVar22 + -0xc;
                                            this->scenarioEvents[_eventIndex].header.year = iVar18 + 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::sortEventsByDate, this)();
                                        _eventIndex = _eventIndex + -1;
                                    }
                                    break;
                                }
                            LAB_004c5f28:
                                _eventIndex = _eventIndex + 1;
                            } while (_eventIndex < this->eventsCount);
                        }
                        local_88 = DAT_GameState::instance.mapAndTime.year;
                        iVar18 = DAT_GameState::instance.mapAndTime.month + 3;
                        if (iVar18 >= 12) {
                            iVar18 = iVar18 - 12;
                            local_88 = local_88 + 1;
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
                            if (local_88 != this->scenarioEvents[_eventIndex].header.year
                                || iVar18 != this->scenarioEvents[_eventIndex].header.month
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
                                iVar22 = this->scenarioEvents[_eventIndex].data.invasion.crusaderArabian;
                                if (invasionVideoPlayed[iVar22] != 0) {
                                    continue;
                                }
                                iVar20 = 0;
                                numInGroup = iVar22 * 4 + 1;
                                for (int k = 0; k < 25; k++) {
                                    iVar20 = iVar20
                                        + this->scenarioEvents[_eventIndex].data.invasion.unitCountsPerUnitType[k];
                                }
                                if (iVar20 >= 25) {
                                    if (iVar20 < 75) {
                                        numInGroup = numInGroup + 1;
                                    } else if (iVar20 < 150) {
                                        numInGroup = numInGroup + 2;
                                    } else {
                                        numInGroup = numInGroup + 3;
                                    }
                                }
                                invasionVideoPlayed[iVar22] = 1;
                                switch (iVar22) {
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
                        if ((DAT_GameState::instance.gameTicksLoadBalancer == 0x97)
                            && (DAT_GameState::instance.mapAndTime.week == 3)) {
                            iVar22 = DAT_GameState::instance.mapAndTime.month + 1;
                            iVar18 = DAT_GameState::instance.mapAndTime.year;
                            if (iVar22 >= 12) {
                                iVar22 = iVar22 - 12;
                                iVar18 = iVar18 + 1;
                            }
                            for (iVar21 = 0; iVar21 < this->eventsCount; iVar21++) {
                                if (iVar18 == this->scenarioEvents[iVar21].header.year
                                    && iVar22 == this->scenarioEvents[iVar21].header.month) {
                                    switch (this->scenarioEvents[iVar21].header.tl_type) {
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
