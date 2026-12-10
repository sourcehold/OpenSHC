/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/Enums/FirePhase.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {
        namespace Enums {
            typedef enum FirePhase {

                FP_STARTING = 0, // 0x00000000
                FP_BURNING = 1, // 0x00000001
                FP_BURNT_OUT = 2 // 0x00000002

            } FirePhase;

            static_assert_cpp98_obj(sizeof(FirePhase) == 4, FirePhase);
        } // namespace Enums
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
