/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/MenuModalBorderStyle.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum MenuModalBorderStyle {

            MMBS_NONE = 0, // 0x00000000
            MMBS_BACKGROUND = 1, // 0x00000001
            MMBS_TITLE_BAR = 2, // 0x00000002
            MMBS_DRAGGABLE = 4, // 0x00000004
            MMBS_DIMMED = 8, // 0x00000008
            MMBS_ROUNDED_BORDER = 16, // 0x00000010
            MMBS_TEXT_EDITOR_FRAME = 32, // 0x00000020
            MMBS_UNNAMED_0x40 = 64, // 0x00000040
            MMBS_ROUNDED_BORDER_COLORED = 128, // 0x00000080
            MMBS_DOUBLE_ROUNDED_BORDER = 256, // 0x00000100
            MMBS_TILED_FRAME = 512, // 0x00000200
            MMBS_FADES_OUT = 1024, // 0x00000400
            MMBS_CAPTURE_INPUT_ONLY_OVER_ITEMS = 2048, // 0x00000800
            MMBS_PASS_THROUGH_INPUT = 4096 // 0x00001000

        } MenuModalBorderStyle;

        static_assert_cpp98_obj(sizeof(MenuModalBorderStyle) == 4, MenuModalBorderStyle);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
