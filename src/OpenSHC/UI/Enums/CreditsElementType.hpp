/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/CreditsElementType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum CreditsElementType {

            CET_NONE = 0, // 0x00000000
            CET_IMAGE = 1, // 0x00000001
            CET_TEXT = 2, // 0x00000002
            CET_HOVER_IMAGE = 3, // 0x00000003
            CET_BORDERED_BOX = 4 // 0x00000004

        } CreditsElementType;

        static_assert_cpp98_obj(sizeof(CreditsElementType) == 4, CreditsElementType);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
