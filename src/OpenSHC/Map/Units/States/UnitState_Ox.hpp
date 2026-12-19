/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Ox.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Ox {

                USOX_CHOOSING_NEXT_TASK = 0, // 0x00000000
                USOX_CARRYING_STONE_TO_STOCKPILE = 1, // 0x00000001
                USOX_UNLOADING_STONE = 2, // 0x00000002
                USOX_GOING_TO_WORKPLACE = 3, // 0x00000003
                USOX_EATING_GRASS = 4 // 0x00000004

            } UnitState_Ox;

            static_assert_cpp98_obj(sizeof(UnitState_Ox) == 4, UnitState_Ox);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
