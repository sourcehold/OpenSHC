/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Ladderman.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Ladderman {

                USLD_IDLING_RELAXED = 1, // 0x00000001
                USLD_IDLING_ALERT = 2, // 0x00000002
                USLD_HOLDING_LADDER = 3 // 0x00000003

            } UnitState_Ladderman;

            static_assert_cpp98_obj(sizeof(UnitState_Ladderman) == 4, UnitState_Ladderman);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
