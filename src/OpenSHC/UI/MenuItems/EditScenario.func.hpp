/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/EditScenario.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/EditScenario.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace EditScenario_Func {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004B8200,
                &OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints)
            SumUnitPoints;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004B8210,
                &OpenSHC::UI::MenuItems::EditScenario::RestoreScenarioGold)
            RestoreScenarioGold;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B8220,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_EditScenario_BaseMenuButtons)
            MenuItemActionHandler_EditScenario_BaseMenuButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B8990,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_EditScenario_DateYearBox)
            MenuItemActionHandler_EditScenario_DateYearBox;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x004B8A50,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_EditScenario_Scrollbar)
            MenuItemActionHandler_EditScenario_Scrollbar;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B8B10,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_EditScenario_EventAndInvasionList)
            MenuItemActionHandler_EditScenario_EventAndInvasionList;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B8BF0,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_EventAndInvasionList)
            MenuItemRenderFunction_EditScenario_EventAndInvasionList;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B9020,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_EditScenario_UpDownButtons)
            MenuItemActionHandler_EditScenario_UpDownButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B9060,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_UpDownButtons)
            MenuItemRenderFunction_EditScenario_UpDownButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004B9610,
                &OpenSHC::UI::MenuItems::EditScenario::CaptureCurrentTimeToUnknownTime01)
            CaptureCurrentTimeToUnknownTime01;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x004B9E50,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_General_EventSlider)
            MenuItemActionHandler_General_EventSlider;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int thumbYPos, int param_3, int thumbHeight, BOOL isDragged), false,
                Address::SHC_3BB0A8C1_0x004BA3C0,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_General_EventSlider)
            MenuItemRenderFunction_General_EventSlider;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BAC20,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_StartDateMonth)
            MenuItemRenderFunction_EditScenario_StartDateMonth;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BAC90,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_StartDate)
            MenuItemRenderFunction_EditScenario_StartDate;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x004BAD70,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_General_MessageScrollbar)
            MenuItemActionHandler_General_MessageScrollbar;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int thumbYPos, int param_3, int thumbHeight, BOOLEnum isDragged), false,
                Address::SHC_3BB0A8C1_0x004BAE30,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_General_Scrollbar)
            MenuItemRenderFunction_General_Scrollbar;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BAE80,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_General_MessageScrollbarUpDown)
            MenuItemRenderFunction_General_MessageScrollbarUpDown;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BBA60,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_General_CreateEventCallbackFunction)
            MenuItemRenderFunction_General_CreateEventCallbackFunction;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BEC40,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_BaseMenuButtons)
            MenuItemRenderFunction_EditScenario_BaseMenuButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BF1D0,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_EditScenario_TextBoxLike)
            MenuItemRenderFunction_EditScenario_TextBoxLike;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004BFFA0,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemRenderFunction_General_EventButtonAndData)
            MenuItemRenderFunction_General_EventButtonAndData;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004C1770,
                &OpenSHC::UI::MenuItems::EditScenario::MenuItemActionHandler_General_CreateEventCallbackFunction)
            MenuItemActionHandler_General_CreateEventCallbackFunction;

        } // namespace EditScenario_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
