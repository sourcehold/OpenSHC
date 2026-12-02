/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Buildings/Enums/BuildingPlacementWarning.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {
        namespace Enums {
            typedef enum BuildingPlacementWarning {

                BPW_NONE = 0, // 0x00000000
                BPW_CATTLE_FARM_TOO_HIGH = 1, // 0x00000001
                BPW_APPLE_FARM_TOO_HIGH = 2, // 0x00000002
                BPW_HOPS_FARM_TOO_HIGH = 3, // 0x00000003
                BPW_WHEAT_FARM_TOO_HIGH = 4 // 0x00000004

            } BuildingPlacementWarning;

            static_assert_cpp98_obj(sizeof(BuildingPlacementWarning) == 4, BuildingPlacementWarning);
        } // namespace Enums
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
