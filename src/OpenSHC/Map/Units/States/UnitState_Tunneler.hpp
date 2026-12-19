/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Tunneler.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Tunneler {

                UST_CHOOSING_IDLE_ANIMATION = 0, // 0x00000000
                UST_WALKING_HIDDEN = 1, // 0x00000001
                UST_WORKING_UNUSED = 2, // 0x00000002
                UST_TUNNELING = 3, // 0x00000003
                UST_COLLAPSING_TUNNEL = 4, // 0x00000004
                UST_IDLING = 5, // 0x00000005
                UST_IDLING_NEAR_ENEMY = 6, // 0x00000006
                UST_WALKING_TO_TUNNEL_SITE = 7, // 0x00000007
                UST_DIGGING_TUNNEL_ENTRANCE = 8, // 0x00000008
                UST_ENTERING_TUNNEL = 9 // 0x00000009

            } UnitState_Tunneler;

            static_assert_cpp98_obj(sizeof(UnitState_Tunneler) == 4, UnitState_Tunneler);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
