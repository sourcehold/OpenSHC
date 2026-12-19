/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Priest.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Priest {

                USPR_GOING_TO_CHURCH = 1, // 0x00000001
                USPR_INSIDE_CHURCH = 2, // 0x00000002
                USPR_GOING_TO_KEEP = 3, // 0x00000003
                USPR_VISITING_KEEP = 4, // 0x00000004
                USPR_GOING_TO_INN = 5, // 0x00000005
                USPR_INSIDE_INN = 6, // 0x00000006
                USPR_PRAYING_AFTER_INN = 7, // 0x00000007
                USPR_GOING_TO_BLESS = 8, // 0x00000008
                USPR_BLESSING = 9, // 0x00000009
                USPR_WORKING_UNUSED = 10, // 0x0000000A
                USPR_PRAYING_OUTSIDE_CHURCH = 11 // 0x0000000B

            } UnitState_Priest;

            static_assert_cpp98_obj(sizeof(UnitState_Priest) == 4, UnitState_Priest);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
