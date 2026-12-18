/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/InGameMenu.func.hpp'
*/

#pragma once

#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/UI/MenuItems/InGameMenu.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace InGameMenu_Func {

            using OpenSHC::Map::Buildings::BuildingFailReasonEnum;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00433230,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_UnknownBinkRelated)
            MenuItemActionHandler_InGameMenu_UnknownBinkRelated;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00433370,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_ProcessScribeAnimationChange)
            MenuItemActionHandler_InGameMenu_ProcessScribeAnimationChange;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int taxesSettingUnk), false, Address::SHC_3BB0A8C1_0x00433560,
                &OpenSHC::UI::MenuItems::InGameMenu::SetTaxesSetting_unknown)
            SetTaxesSetting_unknown;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004335A0,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_ViewToKeeps)
            MenuItemActionHandler_InGameMenu_ViewToKeeps;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00434120,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_Scrolling)
            MenuItemActionHandler_InGameMenu_Scrolling;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00434270,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_MiniMapInteraction)
            MenuItemActionHandler_InGameMenu_MiniMapInteraction;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(BOOLEnum param_1), false, Address::SHC_3BB0A8C1_0x00434340,
                &OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed)
            SetTribesPatrolButtonPressed;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00434350,
                &OpenSHC::UI::MenuItems::InGameMenu::
                    MenuItemActionHandler_InGameMenu_PeasantBuildAndRightClickMenuSelection)
            MenuItemActionHandler_InGameMenu_PeasantBuildAndRightClickMenuSelection;

            MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(int unitID), false, Address::SHC_3BB0A8C1_0x004347F0,
                &OpenSHC::UI::MenuItems::InGameMenu::SomeUnitAndViewportCheck)
            SomeUnitAndViewportCheck;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004348D0,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_UnitSelectionAndControlsUnk)
            MenuItemActionHandler_InGameMenu_UnitSelectionAndControlsUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00437CC0,
                &OpenSHC::UI::MenuItems::InGameMenu::HandleWallTerrainMouseDrag)
            HandleWallTerrainMouseDrag;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00437ED0,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_TriggerPlaceWallCommand)
            MenuItemActionHandler_InGameMenu_TriggerPlaceWallCommand;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(BuildingFailReasonEnum param_1), false,
                Address::SHC_3BB0A8C1_0x004380E0, &OpenSHC::UI::MenuItems::InGameMenu::PlayPlacementWarning)
            PlayPlacementWarning;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00438B60,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_RightClickMenuAndMaybeResets)
            MenuItemActionHandler_InGameMenu_RightClickMenuAndMaybeResets;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00444B80,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_MainButtons)
            MenuItemActionHandler_InGameMenu_MainButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004451C0,
                &OpenSHC::UI::MenuItems::InGameMenu::MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand)
            MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand;

        } // namespace InGameMenu_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
