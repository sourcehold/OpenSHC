/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/CreditsFadeMode.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum CreditsFadeMode {

            CFM_NONE = 0, // 0x00000000
            CFM_FADE_IN = 1, // 0x00000001
            CFM_FADE_OUT = 2 // 0x00000002

        } CreditsFadeMode;

        static_assert_cpp98_obj(sizeof(CreditsFadeMode) == 4, CreditsFadeMode);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
