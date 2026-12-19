/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Spearman.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Spearman {

                USSP_IDLING_RELAXED = 1, // 0x00000001
                USSP_IDLING_ALERT = 2, // 0x00000002
                USSP_PUSHING_AWAY_LADDER = 3, // 0x00000003
                USSP_DIGGING_MOAT_LEGACY = 4, // 0x00000004
                USSP_FILLING_MOAT_LEGACY = 5, // 0x00000005
                USSP_CHEERING = 6 // 0x00000006

            } UnitState_Spearman;

            static_assert_cpp98_obj(sizeof(UnitState_Spearman) == 4, UnitState_Spearman);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
