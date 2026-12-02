/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/LogicHelpers/MacroLayerTile.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace LogicHelpers {
        typedef enum MacroLayerTile {

            MLT_NONE = 0, // 0x00000000
            MLT_EDGE = 1, // 0x00000001
            MLT_PLAIN = 2, // 0x00000002
            MLT_MACRO_2X2 = 4, // 0x00000004
            MLT_MACRO_3X3 = 8, // 0x00000008
            MLT_MACRO_4X4 = 16, // 0x00000010
            MLT_SIZE_MASK = 63, // 0x0000003F
            MLT_PART_STEP = 64, // 0x00000040
            MLT_PART_MASK = 1984, // 0x000007C0
            MLT_MACRO_CANDIDATE = 2048, // 0x00000800
            MLT_VARIANT_STEP = 4096, // 0x00001000
            MLT_VARIANT_MASK = 61440 // 0x0000F000

        } MacroLayerTile;

        static_assert_cpp98_obj(sizeof(MacroLayerTile) == 4, MacroLayerTile);
    } // namespace LogicHelpers
} // namespace Map
} // namespace OpenSHC
