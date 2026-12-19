/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Chicken.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Chicken {

                USCH_CHOOSING_NEXT_ACTION = 0, // 0x00000000
                USCH_CLUCKING_ABOUT = 1, // 0x00000001
                USCH_FLAPPING_AWAY = 2 // 0x00000002

            } UnitState_Chicken;

            static_assert_cpp98_obj(sizeof(UnitState_Chicken) == 4, UnitState_Chicken);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
