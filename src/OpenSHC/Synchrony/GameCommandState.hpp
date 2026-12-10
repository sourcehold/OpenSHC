/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony/GameCommandState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Synchrony {
    typedef enum GameCommandState {

        GCS_UNPROCESSED = 1, // 0x00000001
        GCS_PROCESSED = 10 // 0x0000000A

    } GameCommandState;

    static_assert_cpp98_obj(sizeof(GameCommandState) == 4, GameCommandState);
} // namespace Synchrony
} // namespace OpenSHC
