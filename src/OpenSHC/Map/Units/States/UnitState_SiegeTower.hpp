/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_SiegeTower.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_SiegeTower {

                USTW_MOVING = 1, // 0x00000001
                USTW_WAITING_FOR_CREW = 6, // 0x00000006
                USTW_DOCKING_AT_WALL = 8, // 0x00000008
                USTW_DOCKED = 9 // 0x00000009

            } UnitState_SiegeTower;

            static_assert_cpp98_obj(sizeof(UnitState_SiegeTower) == 4, UnitState_SiegeTower);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
