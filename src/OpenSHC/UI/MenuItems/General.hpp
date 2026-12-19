/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/General.hpp'
*/

#pragma once

#include "OpenSHC/Map/MappersEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace General {

            using OpenSHC::Map::MappersEnum;

            void __cdecl MenuItemRenderFunction_General_MenuMiniMap(int param_1, ...);

            void __cdecl MenuItemRenderFunction_General_AdvancedGameOptions(int param_1, ...);

            void __cdecl MenuItemActionHandler_General_AdvancedGameOptions(int param_1, ...);

            void __cdecl ResetInGameInterfaceState();

            void __cdecl MenuItemActionHandler_General_SetBuildMenuReturnTab(int param_1, ...);

            void __cdecl MenuItemActionHandler_General_PassClickThrough(int param_1, ...);

            HCURSOR __cdecl SetCursorDependingOnProgramState();

            void __cdecl MenuItemActionHandler_General_ToolbarButtonPressed(MappersEnum buttonID);

        } // namespace General
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
