/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_PoleTurner.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_PoleTurner {

                USPT_WAITING_FOR_WOOD = 1, // 0x00000001
                USPT_GOING_TO_GET_WOOD = 2, // 0x00000002
                USPT_RETURNING_WITH_WOOD = 3, // 0x00000003
                USPT_GOING_TO_WORKPLACE = 4, // 0x00000004
                USPT_TURNING_POLE = 5, // 0x00000005
                USPT_LOADING_WOOD = 6, // 0x00000006
                USPT_AWAITING_STORE_SPACE = 7, // 0x00000007
                USPT_TAKING_WEAPON_TO_ARMORY = 8 // 0x00000008

            } UnitState_PoleTurner;

            static_assert_cpp98_obj(sizeof(UnitState_PoleTurner) == 4, UnitState_PoleTurner);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
