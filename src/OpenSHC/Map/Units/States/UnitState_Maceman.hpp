/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Maceman.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Maceman {

                USMC_IDLING_RELAXED = 1, // 0x00000001
                USMC_IDLING_ALERT = 2, // 0x00000002
                USMC_CHEERING = 3, // 0x00000003
                USMC_DIGGING_MOAT_LEGACY = 4, // 0x00000004
                USMC_FILLING_MOAT_LEGACY = 5 // 0x00000005

            } UnitState_Maceman;

            static_assert_cpp98_obj(sizeof(UnitState_Maceman) == 4, UnitState_Maceman);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
