/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Miller.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Miller {

                USM_WAITING_FOR_WHEAT = 1, // 0x00000001
                USM_GOING_TO_WORKPLACE = 2, // 0x00000002
                USM_GOING_TO_GET_WHEAT = 3, // 0x00000003
                USM_RETURNING_WITH_WHEAT = 4, // 0x00000004
                USM_MILLING_FLOUR = 5, // 0x00000005
                USM_WAITING_FOR_FREE_MILL = 6, // 0x00000006
                USM_AWAITING_STORE_SPACE = 7, // 0x00000007
                USM_TAKING_GOODS_TO_STORE = 8 // 0x00000008

            } UnitState_Miller;

            static_assert_cpp98_obj(sizeof(UnitState_Miller) == 4, UnitState_Miller);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
