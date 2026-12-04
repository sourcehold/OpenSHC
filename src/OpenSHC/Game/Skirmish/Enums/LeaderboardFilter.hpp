/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Skirmish/Enums/LeaderboardFilter.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Skirmish {
        namespace Enums {
            typedef enum LeaderboardFilter {

                LBF_ALL_GAMES = 0, // 0x00000000
                LBF_CRUSADER_TRAIL_ONLY = 1, // 0x00000001
                LBF_CUSTOM_GAMES_ONLY = 2 // 0x00000002

            } LeaderboardFilter;

            static_assert_cpp98_obj(sizeof(LeaderboardFilter) == 4, LeaderboardFilter);
        } // namespace Enums
    } // namespace Skirmish
} // namespace Game
} // namespace OpenSHC
