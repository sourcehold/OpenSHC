/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_CageDog.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_CageDog {

                USCD_LOOKING_FOR_ENEMY = 0, // 0x00000000
                USCD_WAITING_IN_KENNEL = 210, // 0x000000D2
                USCD_RETURNING_TO_KENNEL = 211 // 0x000000D3

            } UnitState_CageDog;

            static_assert_cpp98_obj(sizeof(UnitState_CageDog) == 4, UnitState_CageDog);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
