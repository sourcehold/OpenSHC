/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {
        namespace Enums {
            typedef enum BuildingPlacementFailState {

                BPFS_NONE = 0, // 0x00000000
                BPFS_BLOCKED = 1, // 0x00000001
                BPFS_OFF_MAP = 2 // 0x00000002

            } BuildingPlacementFailState;

            static_assert_cpp98_obj(sizeof(BuildingPlacementFailState) == 4, BuildingPlacementFailState);
        } // namespace Enums
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
