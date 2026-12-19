/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Lord.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Lord {

                USLO_RETURNING_TO_KEEP = 1, // 0x00000001
                USLO_RESTING_AT_KEEP = 2, // 0x00000002
                USLO_WALKING_WITH_LADY = 3, // 0x00000003
                USLO_WALKING_TO_PERSON = 5, // 0x00000005
                USLO_TALKING_TO_PERSON = 6, // 0x00000006
                USLO_WALKING_TO_TOWER = 7, // 0x00000007
                USLO_LOOKING_OUT_FROM_TOWER = 8, // 0x00000008
                USLO_TAKING_A_WALK = 11, // 0x0000000B
                USLO_RETREATING_TO_KEEP = 12, // 0x0000000C
                USLO_WAITING_AT_KEEP = 13 // 0x0000000D

            } UnitState_Lord;

            static_assert_cpp98_obj(sizeof(UnitState_Lord) == 4, UnitState_Lord);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
