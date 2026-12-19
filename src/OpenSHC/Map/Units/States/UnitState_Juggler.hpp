/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Juggler.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Juggler {

                USJU_CHOOSING_NEXT_ACT = 0, // 0x00000000
                USJU_WANDERING_AROUND_UNUSED = 1, // 0x00000001
                USJU_JUGGLING_ACT_1 = 2, // 0x00000002
                USJU_JUGGLING_ACT_2 = 3, // 0x00000003
                USJU_JUGGLING_ACT_3 = 4, // 0x00000004
                USJU_JUGGLING_ACT_4_STARTING = 5, // 0x00000005
                USJU_JUGGLING_ACT_4_FINISHING = 6 // 0x00000006

            } UnitState_Juggler;

            static_assert_cpp98_obj(sizeof(UnitState_Juggler) == 4, UnitState_Juggler);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
