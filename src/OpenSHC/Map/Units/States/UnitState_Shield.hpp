/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Shield.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Shield {

                USSH_MOVING = 1, // 0x00000001
                USSH_WAITING_FOR_CREW = 6 // 0x00000006

            } UnitState_Shield;

            static_assert_cpp98_obj(sizeof(UnitState_Shield) == 4, UnitState_Shield);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
