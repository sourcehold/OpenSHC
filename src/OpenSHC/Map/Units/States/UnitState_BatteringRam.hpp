/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_BatteringRam.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_BatteringRam {

                USRM_MOVING = 1, // 0x00000001
                USRM_WAITING_FOR_CREW = 6 // 0x00000006

            } UnitState_BatteringRam;

            static_assert_cpp98_obj(sizeof(UnitState_BatteringRam) == 4, UnitState_BatteringRam);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
