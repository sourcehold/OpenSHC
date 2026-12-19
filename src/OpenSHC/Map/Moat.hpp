/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Moat.hpp'
*/

#pragma once

#include "OpenSHC/Map/Enums/MoatStageByte.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::MoatStageByte;

#pragma pack(push, 1)
    // SIZE: 0x00000010
    typedef struct Moat {

        int tile; // 0x00000000 length: 4
        short x; // 0x00000004 length: 2
        short y; // 0x00000006 length: 2
        short zeroOrTwo; // 0x00000008 length: 2
        undefined1 padding_0xa[2]; // 0x0000000A length: 2
        char owner; // 0x0000000C length: 1
        char fillProgress; // 0x0000000D length: 1
        MoatStageByte stage; // 0x0000000E length: 1
        char diggerCrowding; // 0x0000000F length: 1

    } Moat;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(Moat) == 16, Moat);
} // namespace Map
} // namespace OpenSHC
