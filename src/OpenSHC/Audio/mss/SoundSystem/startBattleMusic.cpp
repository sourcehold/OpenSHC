#include "../SoundSystem.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047ACE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047AB10
        void SoundSystem::startBattleMusic(int troopValueLevel)
        {
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                return;
            }
            DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 2;
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 0;
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 5;
            DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled = 0;
            DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = troopValueLevel;
            DAT_SoundEffectsHelperData1.lastTroopValueCheckTime = timeGetTime();

            if (troopValueLevel != 2) {
                if (DAT_TroopValueState.attackInfo.pendingAttackWaveCount == 0) {
                    DAT_TroopValueState.recountTotalTroopValue();
                }
                int const currentPlayerTotalTroopValue
                    = DAT_TroopValueState.attackInfo
                          .playerTotalTroopValueArray[DAT_GameSynchronyState.currentPlayerSlotID];
                DAT_SoundEffectsHelperData1.playerTroopValueBaseline = currentPlayerTotalTroopValue;
                DAT_SoundEffectsHelperData1.playerTroopValue = currentPlayerTotalTroopValue;

                DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue = 0;
                for (int i = 1; i < 9; ++i) {
                    if (DAT_GameSynchronyState.currentPlayerSlotID == i) {
                        continue;
                    }
                    DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue
                        += DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[i];
                }

                DAT_SoundEffectsHelperData1.enemyTroopValue = DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue;
                DAT_SoundEffectsHelperData1.battleMoodState = 0;
                if (DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue < 100) {
                    troopValueLevel = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel
                        = DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation;
                } else if (DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue < 250) {
                    if ((DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation == 1)
                        || (DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation == 3)) {
                        troopValueLevel = 0;
                        DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = 0;
                        DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 5;
                    } else {
                        troopValueLevel = 1;
                        DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = 1;
                        DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 1;
                    }
                } else {
                    troopValueLevel = 1;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = 1;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 2;
                }
            } else {
                int musicVariantUnk = 3;
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    musicVariantUnk = SEC_RNG.currentNumber1 % 5;
                }
                if ((musicVariantUnk == 0) || (musicVariantUnk == 1)) {
                    troopValueLevel = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = (musicVariantUnk + 1);
                }
                if (musicVariantUnk == 2) {
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE_L1A);
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 1;
                } else if (musicVariantUnk >= 3) {
                    DAT_TroopValueState.recountTotalTroopValue();
                    int const currentPlayerTotalTroopValue
                        = DAT_TroopValueState.attackInfo
                              .playerTotalTroopValueArray[DAT_GameSynchronyState.currentPlayerSlotID];
                    DAT_SoundEffectsHelperData1.playerTroopValueBaseline = currentPlayerTotalTroopValue;
                    DAT_SoundEffectsHelperData1.playerTroopValue = currentPlayerTotalTroopValue;

                    DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue = 0;
                    for (int i = 1; i < 9; ++i) {
                        if (DAT_GameSynchronyState.currentPlayerSlotID == i) {
                            continue;
                        }
                        DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue
                            += DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[i];
                    }

                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 2;
                    DAT_SoundEffectsHelperData1.enemyTroopValue = DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue;
                    DAT_SoundEffectsHelperData1.battleMoodState = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                }
            }

            ++DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation;
            if (4 < DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation) {
                DAT_SoundEffectsHelperData1.SEC_Section1079.battleMusicVariation = 1;
            }
            if (this->playingMusicID != 0) {
                this->fadeOutMusic();
            }

            if (troopValueLevel == 0) {
                switch (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel) {
                case 1:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE1A);
                    return;
                case 2:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE2A);
                    return;
                case 3:
                case 4:
                    SEC_RNG.nextRandomNumber1();
                    switch (SEC_RNG.currentNumber1 % 3) {
                    case 0:
                        this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE3);
                        return;
                    case 1:
                        this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE4);
                        return;
                    default:
                        this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE);
                        return;
                    }
                default:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE2A);
                    return;
                }
            } else if (troopValueLevel == 2) {
                SEC_RNG.nextRandomNumber1();
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    this->endSoundStream(enums::SND_STR_MUSIC);
                    this->musicFadeState = 0;
                    this->playingMusicID = 0;
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel != 1) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE_L2_GLORY1);
                    }
                } else if (SEC_RNG.currentNumber1 % 3 == 0) {
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE_L1A);
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 1;

                } else {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                    this->endSoundStream(enums::SND_STR_MUSIC);
                    this->musicFadeState = 0;
                    this->playingMusicID = 0;
                    DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel = 2;
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE_L2_GLORY1);
                }
                this->markMusicChangePending();
            } else {
                switch (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel) {
                case 1:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE_L1A);
                    return;
                case 2:
                    this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_BATTLE2B);
                    this->markMusicChangePending();
                    return;
                default:
                    return;
                }
            }
        }

    }
}
}
