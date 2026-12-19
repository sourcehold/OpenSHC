/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Slinger.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Slinger {

                USSL_MOVING_LEGACY = 2, // 0x00000002
                USSL_LOADING_SLING = 4, // 0x00000004
                USSL_SWINGING_SLING = 5, // 0x00000005
                USSL_THROWING = 6, // 0x00000006
                USSL_IDLING_ALERT = 8, // 0x00000008
                USSL_IDLING_RELAXED = 11 // 0x0000000B

            } UnitState_Slinger;

            static_assert_cpp98_obj(sizeof(UnitState_Slinger) == 4, UnitState_Slinger);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
