/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_WheatFarmer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_WheatFarmer {

                USWF_WAITING_FOR_FIELD_WORK = 1, // 0x00000001
                USWF_GOING_TO_WORKPLACE = 2, // 0x00000002
                USWF_WALKING_TO_PLOUGH = 3, // 0x00000003
                USWF_PLOUGHING = 4, // 0x00000004
                USWF_SOWING = 5, // 0x00000005
                USWF_WALKING_TO_HARVEST = 6, // 0x00000006
                USWF_HARVESTING = 7, // 0x00000007
                USWF_COLLECTING_SHEAF = 8, // 0x00000008
                USWF_AWAITING_STORE_SPACE = 9, // 0x00000009
                USWF_TAKING_GOODS_TO_STORE = 10 // 0x0000000A

            } UnitState_WheatFarmer;

            static_assert_cpp98_obj(sizeof(UnitState_WheatFarmer) == 4, UnitState_WheatFarmer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
