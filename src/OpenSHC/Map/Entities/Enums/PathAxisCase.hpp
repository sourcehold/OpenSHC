/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/Enums/PathAxisCase.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {
        namespace Enums {
            typedef enum PathAxisCase {

                PAC_NONE = 0, // 0x00000000
                PAC_VERTICAL = 1, // 0x00000001
                PAC_HORIZONTAL = 2, // 0x00000002
                PAC_Y_MAJOR = 3, // 0x00000003
                PAC_X_MAJOR = 4 // 0x00000004

            } PathAxisCase;

            static_assert_cpp98_obj(sizeof(PathAxisCase) == 4, PathAxisCase);
        } // namespace Enums
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
