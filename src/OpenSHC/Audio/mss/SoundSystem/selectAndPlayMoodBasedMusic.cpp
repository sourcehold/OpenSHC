#include "../SoundSystem.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047a340
        void SoundSystem::selectAndPlayMoodBasedMusic()
        {
            SEC_RNG.nextRandomNumber1();
            int someState;
            if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY
                || 50 <= DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentPopulation
                || (DAT_GameSynchronyState.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER
                    && DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION)) {
                someState = SEC_RNG.currentNumber1 % 5;
            } else {
                someState = SEC_RNG.currentNumber1 % 4;
            }

            if (0 < someState) {
                SEC_RNG.nextRandomNumber1();
                if (SEC_RNG.currentNumber1 % 2 == 0) {
                    SEC_RNG.nextRandomNumber1();
                    DAT_SoundEffectsHelperData1.DAT_NegativeCountdownMin1ToMin4Becomes0 = SEC_RNG.currentNumber1 % 4;
                    SEC_RNG.nextRandomNumber1();
                    DAT_SoundEffectsHelperData1.DAT_RandomVariationCurrentPlayingMusic_01 = SEC_RNG.currentNumber1 % 24;
                    this->setupVolumeAndSoundID(
                        (eMusicIDs)(DAT_SoundEffectsHelperData1.DAT_RandomVariationCurrentPlayingMusic_01
                            + DE::SHCDE::MUSIC_OUD1));
                } else {
                    SEC_RNG.nextRandomNumber1();
                    DAT_SoundEffectsHelperData1.field_0x50 = SEC_RNG.currentNumber1 % 4;
                    SEC_RNG.nextRandomNumber1();
                    DAT_SoundEffectsHelperData1.DAT_RandomVariationCurrentPlayingMusic_02 = SEC_RNG.currentNumber1 % 19;
                    this->setupVolumeAndSoundID(
                        (eMusicIDs)(DAT_SoundEffectsHelperData1.DAT_RandomVariationCurrentPlayingMusic_02
                            + DE::SHCDE::MUSIC_FLUTE1));
                }
                this->lastMusicChangeTime = 0;
                return;
            }

            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentPopulation < 50) {
                SEC_RNG.nextRandomNumber1();
                switch (SEC_RNG.currentNumber1 % 5) {
                case 0:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_MAIN);
                    break;
                case 1:
                    if (DAT_SoundEffectsHelperData1.field_0x3c != 0) {
                        this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_AVG2);
                        break;
                    }
                case 2:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_GOOD);
                    break;
                case 3:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_AVG);
                    break;
                case 4:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_SAD2);
                    break;
                }
            } else {
                if (DAT_SoundEffectsHelperData1.field_0x64 == 0) {
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_HAPPY);
                }
                if (DAT_SoundEffectsHelperData1.field_0x64 == 1) {
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_HAPPY2);
                }
                if (DAT_SoundEffectsHelperData1.field_0x64 == 2) {
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_HAPPY3);
                }
                DAT_SoundEffectsHelperData1.field_0x64++;
                if (2 < DAT_SoundEffectsHelperData1.field_0x64) {
                    DAT_SoundEffectsHelperData1.field_0x64 = 0;
                }
            }
            this->lastMusicChangeTime = 0;
            ++DAT_SoundEffectsHelperData1.field_0x3c;
            this->lastMusicChangeTime = 0;
        }

    }
}
}
