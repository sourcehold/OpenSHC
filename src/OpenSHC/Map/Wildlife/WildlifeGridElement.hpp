/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Wildlife/WildlifeGridElement.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Wildlife {

#pragma pack(push, 1)
        // SIZE: 0x000000A0
        typedef struct WildlifeGridElement {

            int firstMember; // 0x00000000 length: 4
            int separateAreaID; // 0x00000004 length: 4
            int unclaimedArea; // 0x00000008 length: 4
            int buildingTiles; // 0x0000000C length: 4
            int keeps; // 0x00000010 length: 4
            int wallTiles; // 0x00000014 length: 4
            int trees; // 0x00000018 length: 4
            int unitCount; // 0x0000001C length: 4
            int stalkedUnitCount; // 0x00000020 length: 4
            int camelCount; // 0x00000024 length: 4
            int lionCount; // 0x00000028 length: 4
            int deerCount; // 0x0000002C length: 4
            int unstalkedUnitCount; // 0x00000030 length: 4
            int dangerProximity; // 0x00000034 length: 4
            int floodLevel; // 0x00000038 length: 4
            int isOnRallyPath; // 0x0000003C length: 4
            int marshTiles; // 0x00000040 length: 4
            int rockyTiles; // 0x00000044 length: 4
            int field_0x48; // 0x00000048 length: 4
            int farmFieldTiles; // 0x0000004C length: 4
            int farmFieldProximity; // 0x00000050 length: 4
            int rabbitCount; // 0x00000054 length: 4
            int campgroundAreaTiles; // 0x00000058 length: 4
            int castlebuildings; // 0x0000005C length: 4
            int castleCoreLevel; // 0x00000060 length: 4
            int castleExtent; // 0x00000064 length: 4
            int castleProximity; // 0x00000068 length: 4
            int isAttackStagingCandidate; // 0x0000006C length: 4
            int averageHeight; // 0x00000070 length: 4
            int isReachedFromSignpost; // 0x00000074 length: 4
            undefined1 padding_0x78[40]; // 0x00000078 length: 40

        } WildlifeGridElement;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(WildlifeGridElement) == 160, WildlifeGridElement);
    } // namespace Wildlife
} // namespace Map
} // namespace OpenSHC
