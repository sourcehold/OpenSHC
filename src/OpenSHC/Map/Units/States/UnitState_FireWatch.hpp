/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_FireWatch.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_FireWatch {

                USFW_RETURNING_FOR_WATER = 1, // 0x00000001
                USFW_LOOKING_OUT_FOR_FIRE = 2, // 0x00000002
                USFW_GOING_TO_FIRE = 3, // 0x00000003
                USFW_DOUSING_FIRE = 4 // 0x00000004

            } UnitState_FireWatch;

            static_assert_cpp98_obj(sizeof(UnitState_FireWatch) == 4, UnitState_FireWatch);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
