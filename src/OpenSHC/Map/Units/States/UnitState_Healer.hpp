/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Healer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Healer {

                USHL_GOING_TO_APOTHECARY = 1, // 0x00000001
                USHL_INSIDE_APOTHECARY = 2, // 0x00000002
                USHL_WANDERING_GARDENS = 3, // 0x00000003
                USHL_WANDERING = 4, // 0x00000004
                USHL_GOING_TO_PLAGUE_CLOUD = 5, // 0x00000005
                USHL_CURING_PLAGUE = 6 // 0x00000006

            } UnitState_Healer;

            static_assert_cpp98_obj(sizeof(UnitState_Healer) == 4, UnitState_Healer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
