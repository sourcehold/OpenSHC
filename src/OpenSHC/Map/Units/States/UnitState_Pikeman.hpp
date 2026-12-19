/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Pikeman.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Pikeman {

                USPK_IDLING_RELAXED = 1, // 0x00000001
                USPK_IDLING_ALERT = 2, // 0x00000002
                USPK_CHEERING = 3, // 0x00000003
                USPK_DIGGING_MOAT_LEGACY = 4, // 0x00000004
                USPK_FILLING_MOAT_LEGACY = 5 // 0x00000005

            } UnitState_Pikeman;

            static_assert_cpp98_obj(sizeof(UnitState_Pikeman) == 4, UnitState_Pikeman);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
