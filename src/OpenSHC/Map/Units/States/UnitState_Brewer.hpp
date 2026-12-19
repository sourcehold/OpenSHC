/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Brewer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Brewer {

                USBR_WAITING_FOR_HOPS = 1, // 0x00000001
                USBR_GOING_TO_GET_HOPS = 2, // 0x00000002
                USBR_RETURNING_WITH_HOPS = 3, // 0x00000003
                USBR_GOING_TO_WORKPLACE = 4, // 0x00000004
                USBR_BREWING_ALE = 5, // 0x00000005
                USBR_LOADING_HOPS = 6, // 0x00000006
                USBR_AWAITING_STORE_SPACE = 7, // 0x00000007
                USBR_TAKING_ALE_TO_STOCKPILE = 8, // 0x00000008
                USBR_RESTING = 9 // 0x00000009

            } UnitState_Brewer;

            static_assert_cpp98_obj(sizeof(UnitState_Brewer) == 4, UnitState_Brewer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
