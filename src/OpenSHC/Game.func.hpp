/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game.func.hpp'
*/

#pragma once

#include "OpenSHC/Game.hpp"
namespace OpenSHC {
namespace Game_Func {

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(int value), false, Address::SHC_3BB0A8C1_0x0044AA70, &OpenSHC::Game::ProcessUnitValueLoss)
    ProcessUnitValueLoss;

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0045ACC0,
        &OpenSHC::Game::VersionUpgradeValidateLadyAndJesterUnitRefs)
    VersionUpgradeValidateLadyAndJesterUnitRefs;

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0045AD10,
        &OpenSHC::Game::VersionUpgradeInitPopularityAndRecruitableDefaults)
    VersionUpgradeInitPopularityAndRecruitableDefaults;

} // namespace Game_Func
} // namespace OpenSHC
