/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_AppleFarmer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_AppleFarmer {

                USAF_CHOOSING_APPLE_TREE = 0, // 0x00000000
                USAF_RESTING = 1, // 0x00000001
                USAF_WALKING_TO_APPLE_TREE = 2, // 0x00000002
                USAF_PICKING_APPLES = 3, // 0x00000003
                USAF_CARRYING_APPLES_TO_ORCHARD = 4, // 0x00000004
                USAF_GOING_TO_WORKPLACE = 5, // 0x00000005
                USAF_AWAITING_STORE_SPACE = 6, // 0x00000006
                USAF_TAKING_GOODS_TO_STORE = 7, // 0x00000007
                USAF_WALKING_TO_NEXT_APPLE_TREE = 8 // 0x00000008

            } UnitState_AppleFarmer;

            static_assert_cpp98_obj(sizeof(UnitState_AppleFarmer) == 4, UnitState_AppleFarmer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
