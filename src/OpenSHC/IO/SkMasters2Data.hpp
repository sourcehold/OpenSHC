/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/IO/SkMasters2Data.hpp'
*/

#pragma once

#include "OpenSHC/IO/SkMasterDataEntry.hpp"

namespace OpenSHC {
namespace IO {

    using OpenSHC::IO::SkMasterDataEntry;

#pragma pack(push, 1)
    // SIZE: 0x000BA868
    typedef struct SkMasters2Data {

        float version; // 0x00000000 length: 4
        int count; // 0x00000004 length: 4
        SkMasterDataEntry entries[250]; // 0x00000008 length: 764000

    } SkMasters2Data;
#pragma pack(pop)

#ifdef UNICODE
    static_assert_cpp98_obj(sizeof(SkMasters2Data) == 967008, SkMasters2Data);
#else
    static_assert_cpp98_obj(sizeof(SkMasters2Data) == 764008, SkMasters2Data);
#endif
} // namespace IO
} // namespace OpenSHC
