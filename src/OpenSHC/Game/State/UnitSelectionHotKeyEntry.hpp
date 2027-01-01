/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/State/UnitSelectionHotKeyEntry.hpp'
*/

#pragma once

#include "OpenSHC/Game/State/UnitIDUIDPair.hpp"

namespace OpenSHC {
namespace Game {
    namespace State {

        using OpenSHC::Game::State::UnitIDUIDPair;

#pragma pack(push, 1)
        // SIZE: 0x00004E20 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        typedef struct UnitSelectionHotKeyEntry {

            UnitIDUIDPair units[OPENSHC_MAX_UNITS]; // 0x00000000 length: 20000

        } UnitSelectionHotKeyEntry;
#pragma pack(pop)

        static_assert_cpp98_obj(
            !OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(UnitSelectionHotKeyEntry) == 20000, UnitSelectionHotKeyEntry);
    } // namespace State
} // namespace Game
} // namespace OpenSHC
