/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/General.func.hpp'
*/

#pragma once

#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/MenuItems/General.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace General_Func {

            using OpenSHC::Map::MappersEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00428150,
                &OpenSHC::UI::MenuItems::General::MenuItemRenderFunction_General_MenuMiniMap)
            MenuItemRenderFunction_General_MenuMiniMap;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00428AC0,
                &OpenSHC::UI::MenuItems::General::MenuItemRenderFunction_General_AdvancedGameOptions)
            MenuItemRenderFunction_General_AdvancedGameOptions;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00429A40,
                &OpenSHC::UI::MenuItems::General::MenuItemActionHandler_General_AdvancedGameOptions)
            MenuItemActionHandler_General_AdvancedGameOptions;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00431990,
                &OpenSHC::UI::MenuItems::General::ResetSomeValuesFunctionUnk)
            ResetSomeValuesFunctionUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00434260,
                &OpenSHC::UI::MenuItems::General::MenuItemActionHandler_General_Unknown2)
            MenuItemActionHandler_General_Unknown2;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00440410,
                &OpenSHC::UI::MenuItems::General::MenuItemFunction_General_Unknown)
            MenuItemFunction_General_Unknown;

            MACRO_FUNCTION_RESOLVER(HCURSOR(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00440430,
                &OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState)
            SetCursorDependingOnProgramState;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(MappersEnum buttonID), false, Address::SHC_3BB0A8C1_0x00444410,
                &OpenSHC::UI::MenuItems::General::MenuItemActionHandler_General_ToolbarButtonPressed)
            MenuItemActionHandler_General_ToolbarButtonPressed;

        } // namespace General_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
