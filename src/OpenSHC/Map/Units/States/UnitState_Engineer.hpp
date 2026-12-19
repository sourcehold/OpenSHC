/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Engineer.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Engineer {

                USEN_IDLING_RELAXED = 1, // 0x00000001
                USEN_IDLING_ALERT = 2, // 0x00000002
                USEN_DIGGING_MOAT_LEGACY = 3, // 0x00000003
                USEN_FILLING_MOAT_LEGACY = 4, // 0x00000004
                USEN_CREWING_SIEGE_ENGINE = 5, // 0x00000005
                USEN_RESETTING = 6, // 0x00000006
                USEN_BUILDING_SIEGE_ENGINE = 7, // 0x00000007
                USEN_WALKING_TO_SIEGE_TENT = 8, // 0x00000008
                USEN_WORKING_AT_OIL_SMELTER = 9, // 0x00000009
                USEN_THROWING_OIL = 10, // 0x0000000A
                USEN_HOLDING_OIL_POT = 11, // 0x0000000B
                USEN_FETCHING_PITCH = 12, // 0x0000000C
                USEN_CARRYING_PITCH_TO_SMELTER = 13, // 0x0000000D
                USEN_TIPPING_PITCH_INTO_SMELTER = 14, // 0x0000000E
                USEN_FILLING_OIL_POT = 15, // 0x0000000F
                USEN_DISBANDING = 16 // 0x00000010

            } UnitState_Engineer;

            static_assert_cpp98_obj(sizeof(UnitState_Engineer) == 4, UnitState_Engineer);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
