/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Synchrony {
    typedef enum GameCommandParameterReadWrite {

        GCPRW_SERIALIZE_INTO_PARAM_1 = 0, // 0x00000000
        GCPRW_DESERIALIZE_FROM_PARAM1 = 1 // 0x00000001

    } GameCommandParameterReadWrite;

    static_assert_cpp98_obj(sizeof(GameCommandParameterReadWrite) == 4, GameCommandParameterReadWrite);
} // namespace Synchrony
} // namespace OpenSHC
