/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Text/Enums/TextInputCapacity.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Text {
    namespace Enums {
        typedef enum TextInputCapacity {

            TIC_AVAILABLE = 0, // 0x00000000
            TIC_FULL = 2 // 0x00000002

        } TextInputCapacity;

        static_assert_cpp98_obj(sizeof(TextInputCapacity) == 4, TextInputCapacity);
    } // namespace Enums
} // namespace Text
} // namespace OpenSHC
