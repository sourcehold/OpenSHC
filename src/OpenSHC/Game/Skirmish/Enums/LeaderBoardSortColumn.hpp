/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Skirmish/Enums/LeaderBoardSortColumn.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Skirmish {
        namespace Enums {
            typedef enum LeaderBoardSortColumn {

                LBSC_UNKNOWN_0 = 0, // 0x00000000
                LBSC_UNKNOWN_1 = 1, // 0x00000001
                LBSC_MISSION = 2, // 0x00000002
                LBSC_DURATION = 3, // 0x00000003
                LBSC_DATE = 4 // 0x00000004

            } LeaderBoardSortColumn;

            static_assert_cpp98_obj(sizeof(LeaderBoardSortColumn) == 4, LeaderBoardSortColumn);
        } // namespace Enums
    } // namespace Skirmish
} // namespace Game
} // namespace OpenSHC
