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

                GBRS_TOWER_BALLISTA = -4, // 0xFFFFFFFC
                GBRS_TOWER_MANGONEL = -3, // 0xFFFFFFFD
                GBRS_WOOD = -2, // 0xFFFFFFFE
                GBRS_WALL_STONE = -1 // 0xFFFFFFFF

            } GiveBackResourceSource;

            static_assert_cpp98_obj(sizeof(GiveBackResourceSource) == 4, GiveBackResourceSource);
        } // namespace Enums
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
