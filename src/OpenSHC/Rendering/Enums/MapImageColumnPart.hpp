/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Rendering/Enums/MapImageColumnPart.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Rendering {
    namespace Enums {
        typedef enum MapImageColumnPart {

            MICP_WHOLE = 0, // 0x00000000
            MICP_RIGHT_HALF = 1, // 0x00000001
            MICP_LEFT_HALF = 2, // 0x00000002
            MICP_MIDDLE = 3 // 0x00000003

        } MapImageColumnPart;

        static_assert_cpp98_obj(sizeof(MapImageColumnPart) == 4, MapImageColumnPart);
    } // namespace Enums
} // namespace Rendering
} // namespace OpenSHC
