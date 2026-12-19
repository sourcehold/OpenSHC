/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_QuarryWorker.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_QuarryWorker {

                USQW_WAITING_AT_OX_TETHER = 1, // 0x00000001
                USQW_WAITING_FOR_STONE_AT_QUARRY = 2, // 0x00000002
                USQW_ESCORTING_OX_TO_STOCKPILE = 3, // 0x00000003
                USQW_GOING_TO_WORKPLACE = 4, // 0x00000004
                USQW_RESTING_UNUSED = 5, // 0x00000005
                USQW_UNLOADING_OX = 6, // 0x00000006
                USQW_RESTING = 7, // 0x00000007
                USQW_CARRYING_STONE_TO_STOCKPILE = 102 // 0x00000066

            } UnitState_QuarryWorker;

            static_assert_cpp98_obj(sizeof(UnitState_QuarryWorker) == 4, UnitState_QuarryWorker);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
