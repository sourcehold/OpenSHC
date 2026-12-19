/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/GFX/UnkBytePair.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace GFX {

#pragma pack(push, 1)
        // SIZE: 0x00000002
        typedef struct UnkBytePair {

            byte neighbourMask; // 0x00000000 length: 1
            byte frameOffset; // 0x00000001 length: 1

        } UnkBytePair;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(UnkBytePair) == 2, UnkBytePair);
    } // namespace GFX
} // namespace Map
} // namespace OpenSHC
