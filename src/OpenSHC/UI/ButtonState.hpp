/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/ButtonState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {

#pragma pack(push, 1)
    // SIZE: 0x00000010
    typedef struct ButtonState {

        int repeatTime_OR_sliderMin_0x0; // 0x00000000 length: 4
        int clickTimestamp_0x4; // 0x00000004 length: 4
        int repeatCount_OR_sliderValue; // 0x00000008 length: 4
        int currentButtonPictureInGm_0xc; // 0x0000000C length: 4

    } ButtonState;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(ButtonState) == 16, ButtonState);
} // namespace UI
} // namespace OpenSHC
