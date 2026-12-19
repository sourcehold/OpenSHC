/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Peasant.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Peasant {

                USP_CHOOSING_CAMPFIRE_SPOT = 0, // 0x00000000
                USP_WALKING_TO_CAMPFIRE = 4, // 0x00000004
                USP_SWEARING_LOYALTY = 5, // 0x00000005
                USP_WALKING_TO_CAMPFIRE_SPOT = 7, // 0x00000007
                USP_WAITING_AT_CAMPFIRE = 8 // 0x00000008

            } UnitState_Peasant;

            static_assert_cpp98_obj(sizeof(UnitState_Peasant) == 4, UnitState_Peasant);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
