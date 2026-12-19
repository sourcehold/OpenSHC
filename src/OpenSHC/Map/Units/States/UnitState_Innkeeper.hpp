/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Innkeeper.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Innkeeper {

                USIK_WAITING_FOR_ALE = 1, // 0x00000001
                USIK_GOING_TO_GET_ALE = 2, // 0x00000002
                USIK_RETURNING_WITH_ALE = 3, // 0x00000003
                USIK_GOING_TO_WORKPLACE = 4, // 0x00000004
                USIK_SERVING_IN_INN = 5 // 0x00000005

            } UnitState_Innkeeper;

            static_assert_cpp98_obj(sizeof(UnitState_Innkeeper) == 4, UnitState_Innkeeper);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
