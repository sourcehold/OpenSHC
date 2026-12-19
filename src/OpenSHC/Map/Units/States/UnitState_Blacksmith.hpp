/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Blacksmith.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Blacksmith {

                USBS_LOOKING_FOR_IRON = 1, // 0x00000001
                USBS_GOING_TO_GET_IRON = 2, // 0x00000002
                USBS_RETURNING_WITH_IRON = 3, // 0x00000003
                USBS_GOING_TO_WORKPLACE = 4, // 0x00000004
                USBS_FORGING_WEAPON = 5, // 0x00000005
                USBS_LOADING_IRON = 6, // 0x00000006
                USBS_AWAITING_STORE_SPACE = 7, // 0x00000007
                USBS_TAKING_WEAPON_TO_ARMORY = 8, // 0x00000008
                USBS_WAITING_FOR_IRON = 9 // 0x00000009

            } UnitState_Blacksmith;

            static_assert_cpp98_obj(sizeof(UnitState_Blacksmith) == 4, UnitState_Blacksmith);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
