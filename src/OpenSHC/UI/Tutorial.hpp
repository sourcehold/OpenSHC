/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Tutorial.hpp'
*/

#pragma once

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace Tutorial {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        void __cdecl MenuModalRenderFunction_TutorialBox_Thunk(int x, int y, int width, int height);

        BOOLEnum __cdecl FileExists(char* param_1);

        void __cdecl InitTutorialStepTransition(int param_1);

        undefined4 __cdecl GetCurrentTutorialStep();

        void __cdecl RecordTutorialPlayerAction(int param_1);

        void __cdecl SetTutorialBuildingActionState(int param_1, BuildingType buildingType);

        void __cdecl ResetTutorialActionTrackers();

        void __cdecl InitTutorialState();

        void __cdecl SetTutorialHintActiveWithTimestamp();

        void __cdecl RenderAnimatedTutorialFloatOverlay(int param_1, int param_2);

        void __cdecl RenderTutorialFloatForUIElement(int param_1);

        void __cdecl MenuModalRenderFunction_TutorialBox(int x, int y, int width, int height);

        void __cdecl UpdateTutorialStepAndProgress();

        BOOLEnum __cdecl Tutorial_IsActionAllowed(undefined4 actionType, int actionParam);

    } // namespace Tutorial
} // namespace UI
} // namespace OpenSHC
