/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace Enums {
            typedef enum TribeInitialMoveState {

                TIMS_NOT_GIVEN = 0, // 0x00000000
                TIMS_GIVEN = 1, // 0x00000001
                TIMS_ROAMING = 2 // 0x00000002

            } TribeInitialMoveState;

            static_assert_cpp98_obj(sizeof(TribeInitialMoveState) == 4, TribeInitialMoveState);
        } // namespace Enums
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
