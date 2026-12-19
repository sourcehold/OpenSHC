/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Monk.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Monk {

                USMK_IDLING_RELAXED = 1, // 0x00000001
                USMK_IDLING_ALERT = 2 // 0x00000002

            } UnitState_Monk;

            static_assert_cpp98_obj(sizeof(UnitState_Monk) == 4, UnitState_Monk);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
