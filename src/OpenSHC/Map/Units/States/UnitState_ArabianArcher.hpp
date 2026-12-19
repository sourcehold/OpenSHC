/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_ArabianArcher.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_ArabianArcher {

                USAA_MOVING_LEGACY = 2, // 0x00000002
                USAA_DRAWING_ARROW = 4, // 0x00000004
                USAA_AIMING = 5, // 0x00000005
                USAA_SHOOTING = 6, // 0x00000006
                USAA_CHEERING = 7, // 0x00000007
                USAA_IDLING_ALERT = 8, // 0x00000008
                USAA_IDLING_RELAXED = 11 // 0x0000000B

            } UnitState_ArabianArcher;

            static_assert_cpp98_obj(sizeof(UnitState_ArabianArcher) == 4, UnitState_ArabianArcher);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
