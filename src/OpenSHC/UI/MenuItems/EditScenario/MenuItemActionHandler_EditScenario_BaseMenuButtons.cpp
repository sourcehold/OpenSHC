#include "../EditScenario.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/ScenarioEvents/InGameEventUnionVersion.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventConditionIndex.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CopyOfScenarioGold.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#include <stdlib.h>

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B8390
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8220
        void EditScenario::MenuItemActionHandler_EditScenario_BaseMenuButtons(int button)
        {
            if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            switch (button) {
            case 3:
                // back to the map's properties with the typed start year
                DAT_MapPropertiesState.SEC_StartingYear
                    = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_START_YEAR));
                if (DAT_MapPropertiesState.year_copy != DAT_MapPropertiesState.SEC_StartingYear) {
                    DAT_GameState.mapAndTime.month = DAT_MapPropertiesState.SEC_StartingMonth;
                    DAT_GameState.mapAndTime.year = DAT_MapPropertiesState.SEC_StartingYear;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
                return;
            case 38:
                // the trader settings; not on a siege map
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE) {
                    DAT_StopHandlingMenuItems = 0;
                    return;
                }
                DAT_MapPropertiesState.indexStored = 0;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_TRADER_SETTINGS, FALSE);
                return;
            case 41: {
                TCHAR text[OPENSHC_EDITOR_VALUE_TEXT_LENGTH];
                // the attacking force on a siege map, the starting goods otherwise
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE) {
                    // The attacking force's rows start at 20
                    DAT_MapPropertiesState.indexStored = 20;
                    DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_SCENARIO_VALUE);
                    // "%d"
#ifdef UNICODE
                    OpenSHC::Global::PrintToDestination(text, TEXT(S__D_005AA7F0),
                        DAT_MapPropertiesState.SEC_SiegeInformation[DAT_MapPropertiesState.indexStored - 20]);
#else
                    OpenSHC::OS::_sprintf(text, s__d_005aa7f0,
                        DAT_MapPropertiesState.SEC_SiegeInformation[DAT_MapPropertiesState.indexStored - 20]);
#endif
                    DAT_UserTextHandlerState.copyIntoTextArray(text);
                    DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                    DAT_MapPropertiesState.DAT_MapEditorUnitPointsSum = DAT_MapPropertiesState.sumUnitPoints();
                    DAT_MenuModalComposition1.activateModalDialog(
                        OpenSHC::UI::Enums::MMT_UNUSED_SIEGE_ATTACKING_FORCE, FALSE);
                    return;
                }
                DAT_MapPropertiesState.indexStored = 0;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_SCENARIO_VALUE);
                // "%d"
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(text, TEXT(S__D_005AA7F0),
                    DAT_MapPropertiesState.SEC_StartingResources[DAT_MissionAestheticsDefinedData
                            .editorResourceRowTypes[DAT_MapPropertiesState.indexStored]]);
#else
                OpenSHC::OS::_sprintf(text, s__d_005aa7f0,
                    DAT_MapPropertiesState.SEC_StartingResources[DAT_MissionAestheticsDefinedData
                            .editorResourceRowTypes[DAT_MapPropertiesState.indexStored]]);
#endif
                DAT_UserTextHandlerState.copyIntoTextArray(text);
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_START_GOODS, FALSE);
                return;
            }
            case 79:
                // the starting popularity slider; not on a siege map
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE) {
                    DAT_StopHandlingMenuItems = 0;
                    return;
                }
                DAT_MenuModalComposition2.setSliderParameters(0, 100, DAT_MapPropertiesState.SEC_StartingPopularity,
                    (undefined*)&DAT_MapPropertiesState.SEC_StartingPopularity,
                    OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                DAT_MenuModalComposition2.textGroup = OpenSHC::DE::SHCDE::TEXT_SCENARIO;
                // "Popularity"
                DAT_MenuModalComposition2.textIndex = 79;
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    OpenSHC::UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 2, DAT_ButtonY + 25);
                return;
            case -1:
                // the start month, from December round to January
                ++DAT_MapPropertiesState.SEC_StartingMonth;
                if (DAT_MapPropertiesState.SEC_StartingMonth >= 12) {
                    DAT_MapPropertiesState.SEC_StartingMonth = 0;
                }
                DAT_GameState.mapAndTime.month = DAT_MapPropertiesState.SEC_StartingMonth;
                DAT_GameState.mapAndTime.year = DAT_MapPropertiesState.SEC_StartingYear;
                return;
            case 42: {
                TCHAR text[OPENSHC_EDITOR_VALUE_TEXT_LENGTH];
                // a new invasion, on an invasion map
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_INVASION) {
                    return;
                }
                DAT_MapPropertiesState.currentEventID = DAT_MapPropertiesState.eventsCount;
                ++DAT_MapPropertiesState.eventsCount;
                DAT_MapPropertiesState.editedEventType = 1;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].resetEvent();
                DAT_MapPropertiesState.SEC_StartingYear
                    = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_START_YEAR));
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year
                    = DAT_MapPropertiesState.SEC_StartingYear;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month
                    = DAT_MapPropertiesState.SEC_StartingMonth;
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_UNKNOWN_14);
                // ""
                DAT_UserTextHandlerState.copyIntoTextArray(TEXT(S__005A5339));
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_SCENARIO_EVENT_YEAR);
                // "%d"
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(text, TEXT(S__D_005AA7F0),
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year);
#else
                OpenSHC::OS::_sprintf(text, s__d_005aa7f0,
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year);
#endif
                DAT_UserTextHandlerState.copyIntoTextArray(text);
                DAT_MapPropertiesState.field_0x1356c = 0;
                DAT_MapPropertiesState.offset = 0;
                DAT_MapPropertiesState.indexStored = 0;
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NEW_INVASION, FALSE);
                return;
            }
            case 43: {
                TCHAR text[OPENSHC_EDITOR_VALUE_TEXT_LENGTH];
                // a new event; not on a just-build map
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_JUST_BUILD) {
                    return;
                }
                DAT_MapPropertiesState.currentEventID = DAT_MapPropertiesState.eventsCount;
                ++DAT_MapPropertiesState.eventsCount;
                DAT_MapPropertiesState.editedEventType = 3;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].initializeScenarioEvent();
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_AUTO_STOP]
                    .enabled = 1;
                // Written out (a for loop over 5 to 7: quick_diff 0.9573 -> 0.9001)
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_FOOD_ACQUIRED]
                    .subType = 10;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_WEAPONS_ACQUIRED]
                    .subType = 10;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_GOODS_ACQUIRED]
                    .subType = 10;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_WEAPONS_ACQUIRED_17]
                    .subType = 10;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_MAXIMUM_CRUELTY]
                    .value = 5;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.scenario.conditions[OpenSHC::Game::ScenarioEvents::Enums::SECI_MAXIMUM_PLEASANTNESS]
                    .value = 5;
                DAT_MapPropertiesState.SEC_StartingYear
                    = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_START_YEAR));
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year
                    = DAT_MapPropertiesState.SEC_StartingYear;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month
                    = DAT_MapPropertiesState.SEC_StartingMonth;
                DAT_MapPropertiesState.invasionTroopIndex = 0;
                DAT_MapPropertiesState.flag = TRUE;
                // fixme: the formatted year is not used (the original does the same, 0x004B86E5)
                // "%d"
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(text, TEXT(S__D_005AA7F0),
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year);
#else
                OpenSHC::OS::_sprintf(text, s__d_005aa7f0,
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year);
#endif
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NEW_EVENT, FALSE);
                return;
            }
            case 168:
                // the attacking force's gold slider, on a siege map
                // textGroup first (168, 169, 61): a shared tail (textIndex first: quick_diff 0.9573 -> 0.9197)
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE) {
                    return;
                }
                DAT_MenuModalComposition2.setSliderParameters(0, 10000,
                    DAT_MapPropertiesState.SEC_StartingResources[OpenSHC::Game::Resources::RT_GOLD],
                    (undefined*)&DAT_MapPropertiesState.SEC_StartingResources[OpenSHC::Game::Resources::RT_GOLD],
                    OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                DAT_MenuModalComposition2.textGroup = OpenSHC::DE::SHCDE::TEXT_SCENARIO;
                // "Starting Gold"
                DAT_MenuModalComposition2.textIndex = 168;
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    OpenSHC::UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 2, DAT_ButtonY + 25);
                return;
            case 169:
                // the attacking force's partial pitch slider, on a siege map
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE) {
                    return;
                }
                DAT_MenuModalComposition2.setSliderParameters(0, 100,
                    DAT_MapPropertiesState.SEC_StartingResources[OpenSHC::Game::Resources::RT_PARTIALPITCH],
                    (undefined*)&DAT_MapPropertiesState
                        .SEC_StartingResources[OpenSHC::Game::Resources::RT_PARTIALPITCH],
                    OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                DAT_MenuModalComposition2.textGroup = OpenSHC::DE::SHCDE::TEXT_SCENARIO;
                // "Starting Pitch"
                DAT_MenuModalComposition2.textIndex = 169;
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    OpenSHC::UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 2, DAT_ButtonY + 25);
                return;
            case 171:
                // the building availability
                DAT_MapPropertiesState.DAT_BuildingAvailabilityScrollbarOffset = 0;
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_BUILDING_AVAILABILITY, FALSE);
                return;
            case 61:
                // the scenario's gold slider, with the extra options on
                if (!DAT_GameState.mapAndTime.editScenarioExtraOptions) {
                    return;
                }
                DAT_CopyOfScenarioGold = DAT_GameState.mapAndTime.scenarioGold;
                DAT_MenuModalComposition2.setSliderParameters(0, 10000, DAT_CopyOfScenarioGold,
                    (undefined*)&DAT_CopyOfScenarioGold, OpenSHC::UI::MenuItems::EditScenario::RestoreScenarioGold);
                DAT_MenuModalComposition2.textGroup = OpenSHC::DE::SHCDE::TEXT_SCENARIO;
                // "Gold"
                DAT_MenuModalComposition2.textIndex = 61;
                DAT_MenuModalComposition2.setExtraActiveModalDialog(
                    OpenSHC::UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 2, DAT_ButtonY + 25);
                return;
            case 166:
                // the rations setting, 0 to 4 and round again, with the extra options on
                if (!DAT_GameState.mapAndTime.editScenarioExtraOptions) {
                    return;
                }
                ++DAT_GameState.mapAndTime.scenarioRationsSetting;
                if (DAT_GameState.mapAndTime.scenarioRationsSetting >= 5) {
                    DAT_GameState.mapAndTime.scenarioRationsSetting = 0;
                }
                return;
            case 167:
                // the tax setting, 0 to 9 and round again, with the extra options on
                if (!DAT_GameState.mapAndTime.editScenarioExtraOptions) {
                    return;
                }
                ++DAT_GameState.mapAndTime.scenarioTaxesSetting;
                if (DAT_GameState.mapAndTime.scenarioTaxesSetting >= 10) {
                    DAT_GameState.mapAndTime.scenarioTaxesSetting = 0;
                }
                return;
            }
        }

    }
}
}
