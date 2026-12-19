/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Mangonel.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Mangonel {

                USMG_CHOOSING_TARGET = 0, // 0x00000000
                USMG_LOADING = 2, // 0x00000002
                USMG_FIRING = 4, // 0x00000004
                USMG_WAITING_FOR_CREW = 6, // 0x00000006
                USMG_WAITING_FOR_TARGET = 7, // 0x00000007
                USMG_AIMING = 8, // 0x00000008
                USMG_REMOVING_WITH_CREW = 9 // 0x00000009

            } UnitState_Mangonel;

            static_assert_cpp98_obj(sizeof(UnitState_Mangonel) == 4, UnitState_Mangonel);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
