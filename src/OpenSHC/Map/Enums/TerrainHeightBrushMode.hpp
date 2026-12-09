/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/TerrainHeightBrushMode.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum TerrainHeightBrushMode {

            THBM_MINIMUM = 0, // 0x00000000
            THBM_MAXIMUM = 1, // 0x00000001
            THBM_SCALE = 2, // 0x00000002
            THBM_FLAT = 5 // 0x00000005

        } TerrainHeightBrushMode;

        static_assert_cpp98_obj(sizeof(TerrainHeightBrushMode) == 4, TerrainHeightBrushMode);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
