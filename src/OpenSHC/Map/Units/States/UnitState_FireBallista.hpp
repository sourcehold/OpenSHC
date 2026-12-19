/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_FireBallista.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_FireBallista {

                USFB_CHOOSING_TARGET = 0, // 0x00000000
                USFB_MOVING = 1, // 0x00000001
                USFB_LOADING = 2, // 0x00000002
                USFB_FIRING = 4, // 0x00000004
                USFB_WAITING_FOR_CREW = 6, // 0x00000006
                USFB_AIMING = 8, // 0x00000008
                USFB_REPOSITIONING = 9 // 0x00000009

            } UnitState_FireBallista;

            static_assert_cpp98_obj(sizeof(UnitState_FireBallista) == 4, UnitState_FireBallista);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
