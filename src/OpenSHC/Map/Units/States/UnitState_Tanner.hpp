/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Tanner.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Tanner {

                USTN_WAITING_FOR_COW = 1, // 0x00000001
                USTN_GETTING_COW = 2, // 0x00000002
                USTN_RETURNING_WITH_COW = 3, // 0x00000003
                USTN_GOING_TO_WORKPLACE = 4, // 0x00000004
                USTN_TANNING_HIDE = 5, // 0x00000005
                USTN_LOADING_HIDE = 6, // 0x00000006
                USTN_AWAITING_STORE_SPACE = 7, // 0x00000007
                USTN_TAKING_ARMOR_TO_ARMORY = 8, // 0x00000008
                USTN_SLAUGHTERING_COW = 9 // 0x00000009

            } UnitState_Tanner;

            static_assert_cpp98_obj(sizeof(UnitState_Tanner) == 4, UnitState_Tanner);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
