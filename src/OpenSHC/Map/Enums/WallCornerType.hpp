/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/WallCornerType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum WallCornerType {

            WCT_NONE = 0, // 0x00000000
            WCT_SOUTHEAST = 1, // 0x00000001
            WCT_SOUTHWEST = 2, // 0x00000002
            WCT_NORTHWEST = 3, // 0x00000003
            WCT_NORTHEAST = 4 // 0x00000004

        } WallCornerType;

        static_assert_cpp98_obj(sizeof(WallCornerType) == 4, WallCornerType);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
