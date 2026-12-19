/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/AIInfoFlag.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum AIInfoFlag {

            AIF_NONE = 0, // 0x00000000
            AIF_RING_1 = 1, // 0x00000001
            AIF_RING_2 = 2, // 0x00000002
            AIF_RING_3 = 4, // 0x00000004
            AIF_RING_4 = 8, // 0x00000008
            AIF_ANY_RING = 15, // 0x0000000F
            AIF_ARCHER_POINT = 16, // 0x00000010
            AIF_NEAR_WIDE_ATTACK_SPOT = 32, // 0x00000020
            AIF_SUPPORT_POINT = 64, // 0x00000040
            AIF_SIEGE_TENT_POINT = 128 // 0x00000080

        } AIInfoFlag;

        static_assert_cpp98_obj(sizeof(AIInfoFlag) == 4, AIInfoFlag);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
