/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Skirmish/Enums/LeaderboardSortColumn.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Skirmish {
        namespace Enums {
            typedef enum LeaderboardSortColumn {

                LSC_UNKNOWN_0 = 0, // 0x00000000
                LSC_UNKNOWN_1 = 1, // 0x00000001
                LSC_MISSION = 2, // 0x00000002
                LSC_DURATION = 3, // 0x00000003
                LSC_DATE = 4 // 0x00000004

            } LeaderboardSortColumn;

            static_assert_cpp98_obj(sizeof(LeaderboardSortColumn) == 4, LeaderboardSortColumn);
        } // namespace Enums
    } // namespace Skirmish
} // namespace Game
} // namespace OpenSHC
