/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Enums/DebugDataMapDataDisplayType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Enums {
        typedef enum DebugDataMapDataDisplayType {

            DDMDDT_CONNECT = 0, // 0x00000000
            DDMDDT_CHIMPS = 1, // 0x00000001
            DDMDDT_FARMLAND = 2, // 0x00000002
            DDMDDT_HUMANS = 3, // 0x00000003
            DDMDDT_MANKIND = 4, // 0x00000004
            DDMDDT_DEER = 5, // 0x00000005
            DDMDDT_ROUTE = 6, // 0x00000006
            DDMDDT_PANIC = 7, // 0x00000007
            DDMDDT_SIEGE = 8, // 0x00000008
            DDMDDT_SLINK = 9 // 0x00000009

        } DebugDataMapDataDisplayType;

        static_assert_cpp98_obj(sizeof(DebugDataMapDataDisplayType) == 4, DebugDataMapDataDisplayType);
    } // namespace Enums
} // namespace Map
} // namespace OpenSHC
