/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Ballista.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Ballista {

                USBA_CHOOSING_TARGET = 0, // 0x00000000
                USBA_LOADING = 2, // 0x00000002
                USBA_FIRING = 4, // 0x00000004
                USBA_WAITING_FOR_CREW = 6, // 0x00000006
                USBA_WAITING_FOR_TARGET = 7, // 0x00000007
                USBA_AIMING = 8, // 0x00000008
                USBA_REMOVING_WITH_CREW = 9 // 0x00000009

            } UnitState_Ballista;

            static_assert_cpp98_obj(sizeof(UnitState_Ballista) == 4, UnitState_Ballista);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
