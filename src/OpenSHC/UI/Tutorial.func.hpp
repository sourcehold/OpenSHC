/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Tutorial.func.hpp'
*/

#pragma once

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/UI/Tutorial.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace Tutorial_Func {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int x, int y, int width, int height), false,
            Address::SHC_3BB0A8C1_0x004ABD10, &OpenSHC::UI::Tutorial::MenuModalRenderFunction_TutorialBox_Thunk)
        MenuModalRenderFunction_TutorialBox_Thunk;

        MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(char* param_1), false, Address::SHC_3BB0A8C1_0x004BC5B0,
            &OpenSHC::UI::Tutorial::FileExists)
        FileExists;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x004BC5F0,
            &OpenSHC::UI::Tutorial::InitTutorialStepTransition)
        InitTutorialStepTransition;

        MACRO_FUNCTION_RESOLVER(undefined4(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BC620,
            &OpenSHC::UI::Tutorial::GetCurrentTutorialStep)
        GetCurrentTutorialStep;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x004BC630,
            &OpenSHC::UI::Tutorial::RecordTutorialPlayerAction)
        RecordTutorialPlayerAction;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, BuildingType buildingType), false,
            Address::SHC_3BB0A8C1_0x004BC690, &OpenSHC::UI::Tutorial::SetTutorialBuildingActionState)
        SetTutorialBuildingActionState;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BC6C0,
            &OpenSHC::UI::Tutorial::ResetTutorialActionTrackers)
        ResetTutorialActionTrackers;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BC6F0, &OpenSHC::UI::Tutorial::InitTutorialState)
        InitTutorialState;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BC770,
            &OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp)
        SetTutorialHintActiveWithTimestamp;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, int param_2), false, Address::SHC_3BB0A8C1_0x004BC790,
            &OpenSHC::UI::Tutorial::RenderAnimatedTutorialFloatOverlay)
        RenderAnimatedTutorialFloatOverlay;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x004BC910,
            &OpenSHC::UI::Tutorial::RenderTutorialFloatForUIElement)
        RenderTutorialFloatForUIElement;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int x, int y, int width, int height), false,
            Address::SHC_3BB0A8C1_0x004BCBA0, &OpenSHC::UI::Tutorial::MenuModalRenderFunction_TutorialBox)
        MenuModalRenderFunction_TutorialBox;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BD1B0,
            &OpenSHC::UI::Tutorial::UpdateTutorialStepAndProgress)
        UpdateTutorialStepAndProgress;

        MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(undefined4 actionType, int actionParam), false,
            Address::SHC_3BB0A8C1_0x004BD800, &OpenSHC::UI::Tutorial::Tutorial_IsActionAllowed)
        Tutorial_IsActionAllowed;

    } // namespace Tutorial_Func
} // namespace UI
} // namespace OpenSHC
