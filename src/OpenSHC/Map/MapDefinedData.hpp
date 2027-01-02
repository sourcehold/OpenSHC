/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/MapDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Map/MapSectionAddress.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::MapSectionAddress;

#pragma pack(push, 1)
    // SIZE: 0x0003304C
    typedef struct MapDefinedData {

        undefined1 padding_0x0[4]; // 0x00000000 length: 4
        char GMNameArray[207][1000]; // 0x00000004 length: 207000
#ifdef UNICODE
        // one more: the statistics with wide names (section 1128)
        MapSectionAddress MapSectionAddressArray[124]; // 0x0003289C length: 1984
#else
        MapSectionAddress MapSectionAddressArray[123]; // 0x0003289C length: 1968
#endif

    } MapDefinedData;
#pragma pack(pop)

#ifdef UNICODE
    static_assert_cpp98_obj(sizeof(MapDefinedData) == 208988, MapDefinedData);
#else
    static_assert_cpp98_obj(sizeof(MapDefinedData) == 208972, MapDefinedData);
#endif
} // namespace Map
} // namespace OpenSHC
