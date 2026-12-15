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

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0045ACC0,
        &OpenSHC::Game::VersionUpgradeValidateLadyAndJesterUnitRefs)
    VersionUpgradeValidateLadyAndJesterUnitRefs;

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0045AD10,
        &OpenSHC::Game::VersionUpgradeInitPopularityAndRecruitableDefaults)
    VersionUpgradeInitPopularityAndRecruitableDefaults;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0045AE00, &OpenSHC::Game::VersionUpgradeResetTeams)
    VersionUpgradeResetTeams;

} // namespace Game_Func
} // namespace OpenSHC
