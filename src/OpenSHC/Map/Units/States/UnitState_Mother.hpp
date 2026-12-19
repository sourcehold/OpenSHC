/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Mother.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Mother {

                USMO_CHOOSING_NEXT_ACTIVITY = 0, // 0x00000000
                USMO_ROCKING_BABY = 1, // 0x00000001
                USMO_FRIGHTENED = 2, // 0x00000002
                USMO_TAKING_A_WALK_UNUSED = 3, // 0x00000003
                USMO_CHATTING = 4, // 0x00000004
                USMO_FLEEING_HOME = 5, // 0x00000005
                USMO_STROLLING_IN_GARDENS = 6, // 0x00000006
                USMO_WALKING_TO_OTHER_MOTHER = 7, // 0x00000007
                USMO_WAITING_FOR_OTHER_MOTHER = 8 // 0x00000008

            } UnitState_Mother;

            static_assert_cpp98_obj(sizeof(UnitState_Mother) == 4, UnitState_Mother);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
