/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Navigation/Enums/PathLinkageConstants.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Navigation {
        namespace Enums {
            typedef enum PathLinkageConstants {

                PLC_NORTH = 1, // 0x00000001
                PLC_NORTH_EAST = 2, // 0x00000002
                PLC_EAST = 4, // 0x00000004
                PLC_SOUTH_EAST = 8, // 0x00000008
                PLC_SOUTH = 16, // 0x00000010
                PLC_SOUTH_WEST = 32, // 0x00000020
                PLC_WEST = 64, // 0x00000040
                PLC_CLEAR_NORTH_WEST = 127, // 0x0000007F
                PLC_NORTH_WEST = 128, // 0x00000080
                PLC_CLEAR_SOUTH_WEST = 223, // 0x000000DF
                PLC_CLEAR_SOUTH_EAST = 247, // 0x000000F7
                PLC_CLEAR_NORTH_EAST = 253 // 0x000000FD

            } PathLinkageConstants;

            static_assert_cpp98_obj(sizeof(PathLinkageConstants) == 4, PathLinkageConstants);
        } // namespace Enums
    } // namespace Navigation
} // namespace Map
} // namespace OpenSHC
