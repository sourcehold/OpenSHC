/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Enums/MissionWonContinueState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Enums {
        typedef enum MissionWonContinueState {

            MWCS_PLAYING = 0, // 0x00000000
            MWCS_WON_ASKING_TO_CONTINUE = 1, // 0x00000001
            MWCS_CONTINUING_AFTER_WIN = 2 // 0x00000002

        } MissionWonContinueState;

        static_assert_cpp98_obj(sizeof(MissionWonContinueState) == 4, MissionWonContinueState);
    } // namespace Enums
} // namespace Game
} // namespace OpenSHC
