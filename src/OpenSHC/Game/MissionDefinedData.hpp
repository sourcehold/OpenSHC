/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/MissionDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Game/CampaignInfoStruct1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Game {

    using OpenSHC::Game::CampaignInfoStruct1;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)
    // SIZE: 0x000016C4
    typedef struct MissionDefinedData {

        char* field_0x0; // 0x00000000 length: 4
        char* field_0x4; // 0x00000004 length: 4
        char* field_0x8; // 0x00000008 length: 4
        char* field_0xc; // 0x0000000C length: 4
        char* field_0x10; // 0x00000010 length: 4
        char* field_0x14; // 0x00000014 length: 4
        char* field_0x18; // 0x00000018 length: 4
        char* field_0x1c; // 0x0000001C length: 4
        char* field_0x20; // 0x00000020 length: 4
        undefined1 padding_0x24[4]; // 0x00000024 length: 4
        CampaignInfoStruct1 campaignMapRegionStates; // 0x00000028 length: 88
        int field_0x80[461]; // 0x00000080 length: 1844
        char* field_0x7b4; // 0x000007B4 length: 4
        char* field_0x7b8; // 0x000007B8 length: 4
        char* field_0x7bc; // 0x000007BC length: 4
        char* field_0x7c0; // 0x000007C0 length: 4
        char* field_0x7c4; // 0x000007C4 length: 4
        char* field_0x7c8; // 0x000007C8 length: 4
        char* field_0x7cc; // 0x000007CC length: 4
        char* field_0x7d0; // 0x000007D0 length: 4
        int GreatestLordTextEntries[18][2]; // 0x000007D4 length: 144
        char MissionSpeechFileNames[20][32]; // 0x00000864 length: 640
        int economicMissionHintCounts[5]; // 0x00000AE4 length: 20
        bool isCrusadeMissionIntroPrepared; // 0x00000AF8 length: 1
        byte field_0xaf9[3]; // 0x00000AF9 length: 3
        int MissionHintCounts[21]; // 0x00000AFC length: 84
        int sortColumn; // 0x00000B50 length: 4
        int ScenarioDescriptionSpriteIDs[26]; // 0x00000B54 length: 104
        int SkirmishTrailMissionPositions[50][2]; // 0x00000BBC length: 400
        int WarchestTrailMissionPositions[30][2]; // 0x00000D4C length: 240
        int ExtremeTrailMissionPositions[30][2]; // 0x00000E3C length: 240
        int SkirmishTrailIconOffsets[50]; // 0x00000F2C length: 200
        int SkirmishTrailMissionRenderData[50][4]; // 0x00000FF4 length: 800
        int crusadeMapLordAnimationFrames[22]; // 0x00001314 length: 88
        BOOLEnum descending; // 0x0000136C length: 4
        int tacticalPowersHelpTextCountdown; // 0x00001370 length: 4
        undefined1 padding_0x1374[8]; // 0x00001374 length: 8
        int HistoryBookEdgeSpriteIDs[50]; // 0x0000137C length: 200
        char HistoricMissionIntroSoundNames[20][32]; // 0x00001444 length: 640

    } MissionDefinedData;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(MissionDefinedData) == 5828, MissionDefinedData);
} // namespace Game
} // namespace OpenSHC
