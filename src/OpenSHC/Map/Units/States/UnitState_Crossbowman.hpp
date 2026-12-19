/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Crossbowman.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Crossbowman {

                USXB_IDLING_RELAXED = 1, // 0x00000001
                USXB_IDLING_ALERT = 2, // 0x00000002
                USXB_MOVING_LEGACY = 3, // 0x00000003
                USXB_WINDING_CROSSBOW = 4, // 0x00000004
                USXB_AIMING = 5, // 0x00000005
                USXB_SHOOTING = 6 // 0x00000006

            } UnitState_Crossbowman;

            static_assert_cpp98_obj(sizeof(UnitState_Crossbowman) == 4, UnitState_Crossbowman);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
