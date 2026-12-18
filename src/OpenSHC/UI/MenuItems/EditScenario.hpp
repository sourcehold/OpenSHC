/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/EditScenario.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace EditScenario {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            void __cdecl SumUnitPoints();

            void __cdecl RestoreScenarioGold();

            void __cdecl MenuItemActionHandler_EditScenario_BaseMenuButtons(int param_1, ...);

            void __cdecl MenuItemActionHandler_EditScenario_DateYearBox(int param_1, ...);

            void __cdecl MenuItemActionHandler_EditScenario_Scrollbar(
                int param_1, int param_2, int* minValue, int* maxValue, int* currentValue);

            void __cdecl MenuItemActionHandler_EditScenario_EventAndInvasionList(int param_1, ...);

            void __cdecl MenuItemRenderFunction_EditScenario_EventAndInvasionList(int param_1, ...);

            void __cdecl MenuItemActionHandler_EditScenario_UpDownButtons(int param_1, ...);

            void __cdecl MenuItemRenderFunction_EditScenario_UpDownButtons(int param_1, ...);

            void __cdecl CaptureCurrentTimeToUnknownTime01();

            void __cdecl MenuItemActionHandler_General_EventSlider(
                int param_1, int param_2, int* minValue, int* maxValue, int* currentValue);

            void __cdecl MenuItemRenderFunction_General_EventSlider(
                int param_1, int thumbYPos, int param_3, int thumbHeight, BOOL isDragged);

            void __cdecl MenuItemRenderFunction_EditScenario_StartDateMonth(int param_1, ...);

            void __cdecl MenuItemRenderFunction_EditScenario_StartDate(int param_1, ...);

            void __cdecl MenuItemActionHandler_General_MessageScrollbar(
                int param_1, int param_2, int* minValue, int* maxValue, int* currentValue);

            void __cdecl MenuItemRenderFunction_General_Scrollbar(
                int param_1, int thumbYPos, int param_3, int thumbHeight, BOOLEnum isDragged);

            void __cdecl MenuItemRenderFunction_General_MessageScrollbarUpDown(int param_1, ...);

            void __cdecl MenuItemRenderFunction_General_CreateEventCallbackFunction(int param_1, ...);

            void __cdecl MenuItemRenderFunction_EditScenario_BaseMenuButtons(int param_1, ...);

            void __cdecl MenuItemRenderFunction_EditScenario_TextBoxLike(int param_1, ...);

            void __cdecl MenuItemRenderFunction_General_EventButtonAndData(int param_1, ...);

            void __cdecl MenuItemActionHandler_General_CreateEventCallbackFunction(int param_1, ...);

        } // namespace EditScenario
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
