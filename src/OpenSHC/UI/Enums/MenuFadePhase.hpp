/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/MenuFadePhase.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum MenuFadePhase {

            MFP_SHOWING = 0, // 0x00000000
            MFP_FADING_IN = 1, // 0x00000001
            MFP_FADING_OUT = 2 // 0x00000002

        } MenuFadePhase;

        static_assert_cpp98_obj(sizeof(MenuFadePhase) == 4, MenuFadePhase);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
