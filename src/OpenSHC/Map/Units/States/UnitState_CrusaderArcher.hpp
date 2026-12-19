/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_CrusaderArcher.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_CrusaderArcher {

                USCA_MOVING_LEGACY = 2, // 0x00000002
                USCA_DRAWING_ARROW = 4, // 0x00000004
                USCA_AIMING = 5, // 0x00000005
                USCA_SHOOTING = 6, // 0x00000006
                USCA_CHEERING = 7, // 0x00000007
                USCA_IDLING_ALERT = 8, // 0x00000008
                USCA_IDLING_RELAXED = 11, // 0x0000000B
                USCA_DIGGING_MOAT_LEGACY = 12, // 0x0000000C
                USCA_FILLING_MOAT_LEGACY = 13 // 0x0000000D

            } UnitState_CrusaderArcher;

            static_assert_cpp98_obj(sizeof(UnitState_CrusaderArcher) == 4, UnitState_CrusaderArcher);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
