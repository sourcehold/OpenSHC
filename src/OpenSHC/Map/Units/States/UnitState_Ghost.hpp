/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Ghost.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Ghost {

                USGH_FADING_IN = 0, // 0x00000000
                USGH_HAUNTING = 1, // 0x00000001
                USGH_VANISHING = 2 // 0x00000002

            } UnitState_Ghost;

            static_assert_cpp98_obj(sizeof(UnitState_Ghost) == 4, UnitState_Ghost);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
