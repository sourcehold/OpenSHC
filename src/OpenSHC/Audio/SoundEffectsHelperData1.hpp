/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Audio/SoundEffectsHelperData1.hpp'
*/

#pragma once

#include "OpenSHC/Audio/MusicControl.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
#include "mmsystem.h"

namespace OpenSHC {
namespace Audio {

    using OpenSHC::Audio::MusicControl;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)
    // SIZE: 0x00000088
    typedef struct SoundEffectsHelperData1 {

        int oudTracksRemaining; // 0x00000000 length: 4
        int DAT_Music_TotalTroopValue; // 0x00000004 length: 4
        int playerTroopValue; // 0x00000008 length: 4
        MusicControl SEC_Section1079; // 0x0000000C length: 32
        int enemyTroopValue; // 0x0000002C length: 4
        undefined4 timerResolution; // 0x00000030 length: 4
        undefined4 battleMoodState; // 0x00000034 length: 4
        int usedSampleCount; // 0x00000038 length: 4
        int moodTracksPlayed; // 0x0000003C length: 4
        int currentOudTrack; // 0x00000040 length: 4
        int lastTroopValueCheckTime; // 0x00000044 length: 4
        int currentFluteTrack; // 0x00000048 length: 4
        int playerTroopValueBaseline; // 0x0000004C length: 4
        int fluteTracksRemaining; // 0x00000050 length: 4
        BOOLEnum isMusicFileLocked; // 0x00000054 length: 4
        BOOLEnum isTimerCallbackRunning; // 0x00000058 length: 4
        int musicDelayIndex; // 0x0000005C length: 4
        int DAT_WinMusicVariation; // 0x00000060 length: 4
        int happyTrackIndex; // 0x00000064 length: 4
        int DAT_LossMusicVariation; // 0x00000068 length: 4
        DWORD DAT_enemyInsideCastleSoundWarningCooldownTimer; // 0x0000006C length: 4
        undefined4 currentBattleTrackID; // 0x00000070 length: 4
        WAVEFORMATEX SND_Waveformat; // 0x00000074 length: 18
        undefined1 padding_0x86[2]; // 0x00000086 length: 2

    } SoundEffectsHelperData1;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(SoundEffectsHelperData1) == 136, SoundEffectsHelperData1);
} // namespace Audio
} // namespace OpenSHC
