/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_MinerIronFetcher.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_MinerIronFetcher {

                USIF_CHECKING_MINE_FOR_IRON = 1, // 0x00000001
                USIF_GOING_TO_WORKPLACE = 2, // 0x00000002
                USIF_AWAITING_STORE_SPACE = 3, // 0x00000003
                USIF_TAKING_IRON_TO_STOCKPILE = 4, // 0x00000004
                USIF_WAITING_FOR_IRON = 5 // 0x00000005

            } UnitState_MinerIronFetcher;

            static_assert_cpp98_obj(sizeof(UnitState_MinerIronFetcher) == 4, UnitState_MinerIronFetcher);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
