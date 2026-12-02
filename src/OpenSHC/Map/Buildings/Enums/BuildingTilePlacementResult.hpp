/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Buildings/Enums/BuildingTilePlacementResult.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {
        namespace Enums {
            typedef enum BuildingTilePlacementResult {

                BTPR_ALLOWED = 0, // 0x00000000
                BTPR_BLOCKED = 1, // 0x00000001
                BTPR_OCCUPIED_BY_BUILDING = 2 // 0x00000002

            } BuildingTilePlacementResult;

            static_assert_cpp98_obj(sizeof(BuildingTilePlacementResult) == 4, BuildingTilePlacementResult);
        } // namespace Enums
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
