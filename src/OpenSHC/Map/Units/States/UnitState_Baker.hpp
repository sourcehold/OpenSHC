/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Baker.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Baker {

                USB_WAITING_FOR_FLOUR = 1, // 0x00000001
                USB_GOING_TO_WORKPLACE = 2, // 0x00000002
                USB_BAKING_BREAD = 3, // 0x00000003
                USB_STARTING_TO_BAKE = 4, // 0x00000004
                USB_AWAITING_STORE_SPACE = 5, // 0x00000005
                USB_TAKING_BREAD_TO_GRANARY = 6, // 0x00000006
                USB_GOING_TO_GET_FLOUR = 7, // 0x00000007
                USB_RETURNING_WITH_FLOUR = 8 // 0x00000008

            } UnitState_Baker;

            static_assert_cpp98_obj(sizeof(UnitState_Baker) == 4, UnitState_Baker);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
