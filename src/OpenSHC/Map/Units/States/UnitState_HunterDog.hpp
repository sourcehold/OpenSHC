/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_HunterDog.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_HunterDog {

                USHD_CHOOSING_NEXT_ACTION = 0, // 0x00000000
                USHD_SITTING_AT_HUT = 1, // 0x00000001
                USHD_COWERING_FROM_ENEMY = 2, // 0x00000002
                USHD_SNIFFING_BESIDE_HUNTER = 3, // 0x00000003
                USHD_TROTTING_AFTER_HUNTER = 4, // 0x00000004
                USHD_RUNNING_AFTER_HUNTER = 5, // 0x00000005
                USHD_WAITING_WHILE_HUNTER_SHOOTS = 6, // 0x00000006
                USHD_RUNNING_TO_KILL = 7, // 0x00000007
                USHD_CIRCLING_KILL = 8, // 0x00000008
                USHD_RETURNING_HOME = 9, // 0x00000009
                USHD_WHIMPERING = 10 // 0x0000000A

            } UnitState_HunterDog;

            static_assert_cpp98_obj(sizeof(UnitState_HunterDog) == 4, UnitState_HunterDog);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
