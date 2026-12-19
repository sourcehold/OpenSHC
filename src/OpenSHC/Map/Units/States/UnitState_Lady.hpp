/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Lady.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Lady {

                USLA_RETURNING_TO_KEEP = 1, // 0x00000001
                USLA_RESTING_IN_KEEP = 2, // 0x00000002
                USLA_GOING_TO_GARDEN = 3, // 0x00000003
                USLA_THINKING_UNUSED = 4, // 0x00000004
                USLA_WALKING_TO_PERSON = 5, // 0x00000005
                USLA_CHATTING_WITH_PERSON = 6, // 0x00000006
                USLA_GOING_TO_CHURCH = 7, // 0x00000007
                USLA_PRAYING_IN_CHURCH = 8, // 0x00000008
                USLA_RETURNING_TO_KEEP_UNUSED = 9, // 0x00000009
                USLA_SILENT_UNUSED = 10 // 0x0000000A

            } UnitState_Lady;

            static_assert_cpp98_obj(sizeof(UnitState_Lady) == 4, UnitState_Lady);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
