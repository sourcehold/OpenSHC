/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/NeighbourMask.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum NeighbourMask {

            NM_NONE = 0, // 0x00000000
            NM_NORTHWEST = 1, // 0x00000001
            NM_WEST = 2, // 0x00000002
            NM_SOUTHWEST = 4, // 0x00000004
            NM_SOUTH = 8, // 0x00000008
            NM_SOUTHEAST = 16, // 0x00000010
            NM_EAST = 32, // 0x00000020
            NM_NORTHEAST = 64, // 0x00000040
            NM_DIAGONALS = 85, // 0x00000055
            NM_NORTH = 128, // 0x00000080
            NM_CARDINALS = 170, // 0x000000AA
            NM_ALL = 255 // 0x000000FF

        } NeighbourMask;

        static_assert_cpp98_obj(sizeof(NeighbourMask) == 4, NeighbourMask);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
