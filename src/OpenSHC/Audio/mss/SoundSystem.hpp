/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Audio/MSS/SoundSystem.hpp'
*/

#pragma once

#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCount.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"
#include "OpenSHC/DE/SHCDE/eMusicIDs.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "Mss32.h"
#include "WinDef.h"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        using OpenSHC::Audio::MSS::SoundFlagsAndLoopCount;
        using OpenSHC::Audio::MSS::enums::SHC_SoundStream;
        using OpenSHC::DE::SHCDE::eMusicIDs;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

        // SIZE: 0x0000328C
        class SoundSystem {
        public:
            DWORD isSoundEnabled; // 0x00000000 length: 4
            HDIGDRIVER digitalDriver; // 0x00000004 length: 4
            BOOLEnum isWaveOutOpen; // 0x00000008 length: 4
            HSTREAM streams[5]; // 0x0000000C length: 20
            int isStreamActive[5]; // 0x00000020 length: 20
            SoundFlagsAndLoopCount streamFlagsAndLoopCount[5]; // 0x00000034 length: 20
            int streamTargetVolume[5]; // 0x00000048 length: 20
            int streamAppliedVolume[5]; // 0x0000005C length: 20
            int streamVolume[5]; // 0x00000070 length: 20
            char currentMusicFilename[200]; // 0x00000084 length: 200
            int musicVolumePercent; // 0x0000014C length: 4
            int currentMusicFileVolume; // 0x00000150 length: 4
            dword musicFadeState; // 0x00000154 length: 4
            dword musicFadeStartTime; // 0x00000158 length: 4
            int isStreamPaused[5]; // 0x0000015C length: 20
            HSAMPLE musicSample; // 0x00000170 length: 4
            int currentMusicFileHandle; // 0x00000174 length: 4
            int nextMusicFileHandle; // 0x00000178 length: 4
            void* musicBuffers[2]; // 0x0000017C length: 8
            int musicBufferSize; // 0x00000184 length: 4
            dword isMusicStopped; // 0x00000188 length: 4
            HSAMPLE sample[32]; // 0x0000018C length: 128
            int sampleSoundIndex[32]; // 0x0000020C length: 128
            int soundSampleSlot[1000]; // 0x0000028C length: 4000
            void* soundFileData[1000]; // 0x0000122C length: 4000
            int soundFileSizes[1000]; // 0x000021CC length: 4000
            int nextSoundIndex; // 0x0000316C length: 4
            int sampleVolume; // 0x00003170 length: 4
            int sampleVolumePercent[32]; // 0x00003174 length: 128
            int isSamplePaused[32]; // 0x000031F4 length: 128
            int playingMusicID; // 0x00003274 length: 4
            int pendingMusicID; // 0x00003278 length: 4
            dword pendingMusicVolume; // 0x0000327C length: 4
            dword fadeInPendingMusic; // 0x00003280 length: 4
            int lastUsedSpeechStream; // 0x00003284 length: 4
            dword lastMusicChangeTime; // 0x00003288 length: 4

        private:
            SoundSystem(SoundSystem const&);
            void operator=(SoundSystem const&);

        public:
            SoundSystem() {};
            ~SoundSystem();

            void endSpeechStreamsAndResetLoopFlags();

            void stopMusicPlayback();

            void endSoundStreamsUnk();

            void endSoundStream(SHC_SoundStream sndStreamIndex);

            BOOLEnum isSampleOrStreamPlaying(SHC_SoundStream streamIndex);

            BOOLEnum shouldSoundXNotBePlaying();

            void setStreamAndSampleVolumeUnk(SHC_SoundStream sndStreamIndex, int volumeParam);

            void restoreMusicVolumeAfterSpeechEnds();

            int loadSoundFileAndGetIndex(char* fileName);

            void findSamplePlaceForSoundUnk(int soundIndex);

            void setupSampleForNextSound(int soundIndex, int sampleVolumePercentage, int samplePan);

            BOOLEnum getAndUpdateSampleStatus(int soundIndex);

            void playSound(int soundIndex);

            void setVolumeUnk(int streamIndex, int volume);

            void deactivateSoundFromMenuFuncUnk();

            void pauseAudioSample();

            void resumeAudioSample();

            void mapLoadingAndLaunchGameRelated1();

            void setupVolumeAndSoundID(eMusicIDs soundID);

            void setupVolumeAndSoundIDWithMultiplier(eMusicIDs soundID, int soundMultiplier);

            void markMusicChangePending();

            void setSomeSoundTime();

            void setupVolumeAndSoundID0xF0_100();

            void selectAndPlayMoodBasedMusic();

            void setSection1079_28_4_(int param_1);

            void playBattleGloryMusicIfConditionsMet();

            void playDarMehqOrGlory();

            void playWinMusicVariation();

            void setupLossMusic();

            void shutdownSoundSystem();

            void playMusicUnk();

            void stopAllActiveSounds();

            void endSpeechSoundStreams();

            void playRandomMusic02(int param_1);

            void handleBattleEndMusicTransition();

            void playSoundStreamUnk(
                SHC_SoundStream sndStreamIndex, char* filename, SoundFlagsAndLoopCount flagsAndLoopCount);

            void playMusicFileByName(char* filename);

            void playOrSetupMusicUnk(char* filename, int someVolumeUnk);

            void playOrEndMusicUnk(char* filename, int volume);

            void openSound(char* filePath);

            void playOnSfx1SoundStreamOnceOrOnRepeatUnk(char* filename);

            void playSoundOnSoundStream2(char* filename);

            void playSoundOnSpeechStream(char* filename);

            void playSpeechSfx(char* soundFileName);

            void playAmbientStreamWithLoop(char* param_1);

            void playSomeMusicUnk(char* filename, SoundFlagsAndLoopCount flagsAndLoop);

            void playOnSfx1SoundStreamUnk(char* soundFileName, SoundFlagsAndLoopCount flagsAndLoopCount);

            void playSoundOnSfxSoundStream2(char* filename, SoundFlagsAndLoopCount flagsAndLoopCount);

            void playSoundOnStream3Unk(char* filename, SoundFlagsAndLoopCount flagsAndLoopCount);

            void activateSoundFromMenuFuncUnk();

            void playRandomAmbientMusic();

            void playRandomBackgroundMusicUnk();

            void initMiles();
        };

        static_assert_cpp98_obj(sizeof(SoundSystem) == 12940, SoundSystem);

#pragma pack(pop)

    } // namespace MSS
} // namespace Audio
} // namespace OpenSHC
