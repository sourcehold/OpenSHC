/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_FireEater.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_FireEater {

                USFE_CHOOSING_NEXT_ACT = 0, // 0x00000000
                USFE_WANDERING_AROUND_UNUSED = 1, // 0x00000001
                USFE_EATING_FIRE_ACT_1 = 2, // 0x00000002
                USFE_EATING_FIRE_ACT_2 = 3, // 0x00000003
                USFE_EATING_FIRE_ACT_3 = 4 // 0x00000004

            } UnitState_FireEater;

            static_assert_cpp98_obj(sizeof(UnitState_FireEater) == 4, UnitState_FireEater);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
