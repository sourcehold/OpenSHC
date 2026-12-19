/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/MenuOptionsAction.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum MenuOptionsAction {

            MOA_QUIT_MISSION_TO_MAP_CHOICE = -7, // 0x-0000007
            MOA_QUIT_MISSION = 7, // 0x00000007
            MOA_EXIT_CRUSADER = 9, // 0x00000009
            MOA_OVERWRITE_FILE = 30, // 0x0000001E
            MOA_LOADING = 31, // 0x0000001F
            MOA_SAVING = 32, // 0x00000020
            MOA_QUIT_WITHOUT_SAVING = 43, // 0x0000002B
            MOA_RESTART_MISSION = 44, // 0x0000002C
            MOA_AUTO_SAVING = 46, // 0x0000002E
            MOA_LEAVE_THE_CASTLE = 47, // 0x0000002F
            MOA_INVASION = 49, // 0x00000031
            MOA_QUIT_MISSION_TO_MISSION_SELECT = 1000, // 0x000003E8
            MOA_RECEIVING_MAP = 2000 // 0x000007D0

        } MenuOptionsAction;

        static_assert_cpp98_obj(sizeof(MenuOptionsAction) == 4, MenuOptionsAction);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
