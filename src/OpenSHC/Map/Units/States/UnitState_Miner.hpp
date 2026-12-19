/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Miner.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Miner {

                USMN_WORKING_IN_MINE = 1, // 0x00000001
                USMN_GOING_TO_WORKPLACE = 2 // 0x00000002

            } UnitState_Miner;

            static_assert_cpp98_obj(sizeof(UnitState_Miner) == 4, UnitState_Miner);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
