/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/ClimbData.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)
    // SIZE: 0x00000204
    typedef struct ClimbData {

        BOOLEnum canBeUsed; // 0x00000000 length: 4
        int type; // 0x00000004 length: 4
        int climbDataRelated; // 0x00000008 length: 4
        int buildingID; // 0x0000000C length: 4
        int unitID; // 0x00000010 length: 4
        int sourceUID; // 0x00000014 length: 4
        BOOLEnum isRecognizedByPathfinding; // 0x00000018 length: 4
        int bottomXPosition; // 0x0000001C length: 4
        int bottomYPosition; // 0x00000020 length: 4
        int bottomTilePosition; // 0x00000024 length: 4
        int topXPosition; // 0x00000028 length: 4
        int topYPosition; // 0x0000002C length: 4
        int topTilePositionUnk; // 0x00000030 length: 4
        int area; // 0x00000034 length: 4
        int wallGroupAreaID; // 0x00000038 length: 4
        int numberOfUnitsUsing; // 0x0000003C length: 4
        int unitIDs[50]; // 0x00000040 length: 200
        int unitUIDs[50]; // 0x00000108 length: 200
        int ladderDirection; // 0x000001D0 length: 4
        int field_0x1d4; // 0x000001D4 length: 4
        undefined1 padding_0x1d8[12]; // 0x000001D8 length: 12
        int owner; // 0x000001E4 length: 4
        int buildingArea; // 0x000001E8 length: 4
        undefined1 padding_0x1ec[24]; // 0x000001EC length: 24

    } ClimbData;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(ClimbData) == 516, ClimbData);
} // namespace Map
} // namespace OpenSHC
