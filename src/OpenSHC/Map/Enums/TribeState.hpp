/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/TribeState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum TribeState {

            TRS_UNUSED = 0, // 0x00000000
            TRS_ACTIVE = 2, // 0x00000002
            TRS_DISBANDED = 3 // 0x00000003

        } TribeState;

        static_assert_cpp98_obj(sizeof(TribeState) == 4, TribeState);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
