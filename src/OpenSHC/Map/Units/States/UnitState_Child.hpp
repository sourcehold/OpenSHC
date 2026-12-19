/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Child.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Child {

                USCI_CHOOSING_NEXT_GAME = 0, // 0x00000000
                USCI_STANDING_IDLE = 1, // 0x00000001
                USCI_RUNNING_AROUND_UNUSED = 3, // 0x00000003
                USCI_RUNNING_HOME = 4, // 0x00000004
                USCI_WALKING_HOME = 5, // 0x00000005
                USCI_PLAYING_BALL_FIRST = 6, // 0x00000006
                USCI_WALKING_TO_BALL_PARTNER = 7, // 0x00000007
                USCI_LOOKING_FOR_BALL_PARTNER = 8, // 0x00000008
                USCI_PLAYING_BALL_SECOND = 9, // 0x00000009
                USCI_PLAYING_PATACAKE_FIRST = 10, // 0x0000000A
                USCI_WALKING_TO_PATACAKE_PARTNER = 11, // 0x0000000B
                USCI_LOOKING_FOR_PATACAKE_PARTNER = 12, // 0x0000000C
                USCI_PLAYING_PATACAKE_SECOND = 13, // 0x0000000D
                USCI_LEADING_GROUP = 14, // 0x0000000E
                USCI_FOLLOWING_GROUP_LEADER = 15, // 0x0000000F
                USCI_GATHERING_GROUP = 16, // 0x00000010
                USCI_CHASING_UNIT = 17, // 0x00000011
                USCI_FOLLOWING_LORD = 18 // 0x00000012

            } UnitState_Child;

            static_assert_cpp98_obj(sizeof(UnitState_Child) == 4, UnitState_Child);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
