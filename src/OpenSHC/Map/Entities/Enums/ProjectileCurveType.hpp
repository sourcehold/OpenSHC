/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/Enums/ProjectileCurveType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {
        namespace Enums {
            typedef enum ProjectileCurveType {

                PCT_SOLVE_ANGLE = 0, // 0x00000000
                PCT_SOLVE_VELOCITY = 1, // 0x00000001
                PCT_SOLVE_VELOCITY_LOW_ARC = 2, // 0x00000002
                PCT_RANDOM_ARC = 3, // 0x00000003
                PCT_RANDOM_SCATTER = 4, // 0x00000004
                PCT_DRIFT = 5, // 0x00000005
                PCT_SOLVE_ANGLE_CAPPED = 6, // 0x00000006
                PCT_NONE = 7, // 0x00000007
                PCT_RANDOM_ARC_BY_SOURCE = 8, // 0x00000008
                PCT_FLAT = 9, // 0x00000009
                PCT_RISING = 10 // 0x0000000A

            } ProjectileCurveType;

            static_assert_cpp98_obj(sizeof(ProjectileCurveType) == 4, ProjectileCurveType);
        } // namespace Enums
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
