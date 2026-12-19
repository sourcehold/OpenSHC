/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_FireThrower.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_FireThrower {

                USFT_MOVING = 2, // 0x00000002
                USFT_PREPARING_THROW = 4, // 0x00000004
                USFT_AIMING = 5, // 0x00000005
                USFT_THROWING = 6, // 0x00000006
                USFT_IDLING_ALERT = 8, // 0x00000008
                USFT_IDLING_RELAXED = 11 // 0x0000000B

            } UnitState_FireThrower;

            static_assert_cpp98_obj(sizeof(UnitState_FireThrower) == 4, UnitState_FireThrower);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
