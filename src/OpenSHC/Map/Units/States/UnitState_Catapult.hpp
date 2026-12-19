/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Catapult.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Catapult {

                USCP_CHOOSING_TARGET = 0, // 0x00000000
                USCP_MOVING = 1, // 0x00000001
                USCP_LOADING = 2, // 0x00000002
                USCP_FIRING = 4, // 0x00000004
                USCP_WAITING_FOR_CREW = 6, // 0x00000006
                USCP_AIMING = 8, // 0x00000008
                USCP_REPOSITIONING = 9 // 0x00000009

            } UnitState_Catapult;

            static_assert_cpp98_obj(sizeof(UnitState_Catapult) == 4, UnitState_Catapult);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
