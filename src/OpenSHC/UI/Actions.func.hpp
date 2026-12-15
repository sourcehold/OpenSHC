/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Actions.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/Actions.hpp"
namespace OpenSHC {
namespace UI {
    namespace Actions_Func {

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x0042C620,
            &OpenSHC::UI::Actions::LaunchSinglePlayerGameUnk)
        LaunchSinglePlayerGameUnk;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004381D0, &OpenSHC::UI::Actions::PlaceUnit)
        PlaceUnit;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int* whichCastle), false, Address::SHC_3BB0A8C1_0x00441270,
            &OpenSHC::UI::Actions::LaunchSkirmishGame)
        LaunchSkirmishGame;

    } // namespace Actions_Func
} // namespace UI
} // namespace OpenSHC
