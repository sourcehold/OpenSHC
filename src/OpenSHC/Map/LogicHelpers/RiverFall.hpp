/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/LogicHelpers/RiverFall.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace LogicHelpers {
        typedef enum RiverFall {

            RF_SOUTH_AND_EAST_SIDES = 1, // 0x00000001
            RF_SOUTH_SIDE = 2, // 0x00000002
            RF_EAST_SIDE = 4 // 0x00000004

        } RiverFall;

        static_assert_cpp98_obj(sizeof(RiverFall) == 4, RiverFall);
    } // namespace LogicHelpers
} // namespace Map
} // namespace OpenSHC
