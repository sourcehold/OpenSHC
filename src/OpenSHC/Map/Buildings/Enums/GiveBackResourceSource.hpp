/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Buildings/Enums/GiveBackResourceSource.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {
        namespace Enums {
            typedef enum GiveBackResourceSource {

                GBRS_TOWER_BALLISTA = -4, // 0x-0000004
                GBRS_TOWER_MANGONEL = -3, // 0x-0000003
                GBRS_WOOD = -2, // 0x-0000002
                GBRS_WALL_STONE = -1 // 0x-0000001

            } GiveBackResourceSource;

            static_assert_cpp98_obj(sizeof(GiveBackResourceSource) == 4, GiveBackResourceSource);
        } // namespace Enums
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
