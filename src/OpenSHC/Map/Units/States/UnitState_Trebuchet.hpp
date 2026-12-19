/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Trebuchet.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Trebuchet {

                USTB_CHOOSING_TARGET = 0, // 0x00000000
                USTB_LOADING = 2, // 0x00000002
                USTB_FIRING = 4, // 0x00000004
                USTB_WAITING_FOR_CREW = 6, // 0x00000006
                USTB_AIMING = 8 // 0x00000008

            } UnitState_Trebuchet;

            static_assert_cpp98_obj(sizeof(UnitState_Trebuchet) == 4, UnitState_Trebuchet);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
