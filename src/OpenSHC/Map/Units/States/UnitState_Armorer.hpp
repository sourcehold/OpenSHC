/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Armorer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Armorer {

                USAR_LOOKING_FOR_IRON = 1, // 0x00000001
                USAR_GOING_TO_GET_IRON = 2, // 0x00000002
                USAR_RETURNING_WITH_IRON = 3, // 0x00000003
                USAR_GOING_TO_WORKPLACE = 4, // 0x00000004
                USAR_FORGING_ARMOR = 5, // 0x00000005
                USAR_LOADING_IRON = 6, // 0x00000006
                USAR_AWAITING_STORE_SPACE = 7, // 0x00000007
                USAR_TAKING_ARMOR_TO_ARMORY = 8, // 0x00000008
                USAR_WAITING_FOR_IRON = 9 // 0x00000009

            } UnitState_Armorer;

            static_assert_cpp98_obj(sizeof(UnitState_Armorer) == 4, UnitState_Armorer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
