/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Cow.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Cow {

                USCW_GRAZING = 0, // 0x00000000
                USCW_FOLLOWING_TANNER_UNUSED = 2, // 0x00000002
                USCW_GIVING_MILK = 3, // 0x00000003
                USCW_FOLLOWING_TANNER = 4, // 0x00000004
                USCW_WAITING_AT_TANNERY = 5, // 0x00000005
                USCW_BEING_SLAUGHTERED = 6 // 0x00000006

            } UnitState_Cow;

            static_assert_cpp98_obj(sizeof(UnitState_Cow) == 4, UnitState_Cow);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
