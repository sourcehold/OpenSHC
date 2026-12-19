/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Jester.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Jester {

                USJE_RETURNING_TO_KEEP = 1, // 0x00000001
                USJE_RESTING_IN_KEEP = 2, // 0x00000002
                USJE_GOING_TO_TEASE_PERSON = 3, // 0x00000003
                USJE_TEASING_PERSON = 4, // 0x00000004
                USJE_GOING_TO_INN = 5, // 0x00000005
                USJE_STAYING_IN_INN = 6, // 0x00000006
                USJE_HOPPING_AROUND = 7, // 0x00000007
                USJE_JUGGLING = 8 // 0x00000008

            } UnitState_Jester;

            static_assert_cpp98_obj(sizeof(UnitState_Jester) == 4, UnitState_Jester);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
