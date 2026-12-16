#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047B890
        void SoundSystem::playRandomAmbientMusic()
        {
            if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY && DAT_GameCore.getAreWeInAInGameMenu()
                && DAT_GameCore.currentMenuViewType != UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .id
                        <= 0
                    || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordID <= 0) {
                    DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
                } else {
                    if (0 < DAT_TroopValueState.attackInfo.buildingDamageEventCount
                        && DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount == 1) {
                        DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount = 2;
                        /* "the enemy has breached the walls!" */
                        DAT_SFXState.playWAVSFX(s_General_Warning15_wav_005a6ce4);
                    }
                    if (DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount != 0) {
                        DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount = 0;
                        if (90000 < timeGetTime()
                                - DAT_SoundEffectsHelperData1.DAT_enemyInsideCastleSoundWarningCooldownTimer) {
                            /* the enemy are inside the castle! */
                            DAT_SFXState.playWAVSFX(s_General_Warning4_wav_005a6ccc);
                            DAT_SoundEffectsHelperData1.DAT_enemyInsideCastleSoundWarningCooldownTimer = timeGetTime();
                        }
                    }
                }
            }
            if (200 < DAT_GameCore.mapTimeInTicks - DAT_GameCore.someSoundMatchTime_1) {
                DAT_GameCore.battleLevel = DAT_GameCore.cowPoisonTrackerUnk;
                DAT_GameCore.someSoundMatchTime_1 = DAT_GameCore.mapTimeInTicks;
                DAT_GameCore.cowPoisonTrackerUnk = 0;
            }
            if (0 < this->sec_Section1055_0x3274 && this->musicFadeState != 0) {
                if (this->musicFadeState == 2) {
                    unsigned int const transitionPercent = (timeGetTime() - this->someSoundTime_0x158) / 10;
                    if (transitionPercent >= 100) {
                        this->stopMusicPlayback();
                        this->sec_Section1055_0x3274 = 0;
                        this->musicFadeState = 0;
                    } else {
                        this->setStreamAndSampleVolumeUnk(enums::SND_STR_MUSIC,
                            ((100 - transitionPercent) * this->streamFileVolumeNextUnk_0x48[0]) / 100);
                        return;
                    }
                }
                if (this->musicFadeState == 1) {
                    unsigned int const transitionPercent = (timeGetTime() - this->someSoundTime_0x158) / 200;
                    if (transitionPercent >= 100) {
                        this->setStreamAndSampleVolumeUnk(
                            enums::SND_STR_MUSIC, (100 * this->streamFileVolumeNextUnk_0x48[0]) / 100);
                        this->musicFadeState = 0;
                    } else {
                        this->setStreamAndSampleVolumeUnk(
                            enums::SND_STR_MUSIC, (transitionPercent * this->streamFileVolumeNextUnk_0x48[0]) / 100);
                        return;
                    }
                }
            }
            if (this->currentSoundID_0x3278 != this->sec_Section1055_0x3274 && 0 < this->currentSoundID_0x3278) {
                if (this->mbr_0x3280 == 1) {
                    this->musicFadeState = 1;
                    this->someSoundTime_0x158 = timeGetTime();
                    this->mbr_0x3280 = 0;
                }
                if (DAT_SFXDefinedData.Pointers[this->currentSoundID_0x3278].unknownFlag_0x4) {
                    this->playOrSetupMusicUnk(DAT_SFXDefinedData.Pointers[this->currentSoundID_0x3278].musicFile,
                        this->currentSoundIDVolumeUnk_0x327c);
                    this->sec_Section1055_0x3274 = this->currentSoundID_0x3278;
                } else {
                    this->playOrEndMusicUnk(DAT_SFXDefinedData.Pointers[this->currentSoundID_0x3278].musicFile,
                        this->currentSoundIDVolumeUnk_0x327c);
                    this->sec_Section1055_0x3274 = this->currentSoundID_0x3278;
                    this->currentSoundID_0x3278 = 0;
                }
            }

            if ((DAT_GameCore.getAreWeInAInGameMenu()
                    || (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_SCENARIO_DESCRIPTION
                        && DAT_GameCore.gameSuspended != 0))
                && DAT_GameCore.gameMode_2 != Game::GM_CRUSADER_TUTORIAL
                && DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                if (DAT_TroopValueState.attackInfo.pendingAttackWaveCount != 0
                    && 0 < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .totalEnemyUnitsCount) {
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.field_0x1c) {
                        this->playRandomMusic02(2);
                    } else {
                        this->playRandomMusic02(1);
                    }
                    DAT_TroopValueState.attackInfo.pendingAttackWaveCount = 0;
                }
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    if ((DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].totalEnemyUnitsCount
                            == 0)
                        && (DAT_SoundEffectsHelperData1.SEC_Section1079.field_0x1c == 0)) {
                        DAT_SoundSystemState.handleBattleEndMusicTransition();
                    }
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel != 0
                        && DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel == 2
                        && 30000 < timeGetTime() - DAT_SoundEffectsHelperData1.DAT_SomeSoundTime2) {
                        DAT_SoundEffectsHelperData1.DAT_SomeSoundTime2 = timeGetTime();
                        DAT_TroopValueState.recountTotalTroopValue();

                        int const currentPlayerTotalTroopValue
                            = DAT_TroopValueState.attackInfo
                                  .playerTotalTroopValueArray[DAT_GameSynchronyState.currentPlayerSlotID];

                        int enemyPlayerTotalTroopValue = 0;
                        for (int i = 1; i < 9; ++i) {
                            if (DAT_GameSynchronyState.currentPlayerSlotID == i) {
                                continue;
                            }
                            enemyPlayerTotalTroopValue += DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[i];
                        }

                        if (DAT_SoundEffectsHelperData1.playerTroopValueBaseline < 1) {
                            DAT_SoundEffectsHelperData1.playerTroopValueBaseline = 1;
                        }
                        int somePercentage1 = (currentPlayerTotalTroopValue * 100)
                            / DAT_SoundEffectsHelperData1.playerTroopValueBaseline;
                        if (100 < somePercentage1) {
                            somePercentage1 = 100;
                        }
                        DAT_SoundEffectsHelperData1.playerTroopValue = currentPlayerTotalTroopValue;

                        if (DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue < 1) {
                            DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue = 1;
                        }
                        int somePercentage2 = (enemyPlayerTotalTroopValue * 100)
                            / DAT_SoundEffectsHelperData1.DAT_Music_TotalTroopValue;
                        if (100 < somePercentage2) {
                            somePercentage2 = 100;
                        }
                        DAT_SoundEffectsHelperData1.enemyTroopValue = enemyPlayerTotalTroopValue;

                        int const someValue = somePercentage1 - somePercentage2;
                        if (someValue > 20) {
                            DAT_SoundEffectsHelperData1.battleMoodState = 1;
                        } else if (someValue < -20) {
                            DAT_SoundEffectsHelperData1.battleMoodState = 2;
                        } else {
                            DAT_SoundEffectsHelperData1.battleMoodState = 0;
                        }
                    }
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                        return;
                    }
                }
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.field_0x1c != 0) {
                    this->playRandomMusic02(2);
                } else if (0
                        < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].totalEnemyUnitsCount
                    && !DAT_TroopValueState.attackInfo.lowTroopValueRelated) {
                    this->playRandomMusic02(1);
                    this->playBattleGloryMusicIfConditionsMet();
                }

                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    return;
                }

                if (this->sec_Section1055_0x3274 != 0) {
                    if (!this->isSampleOrStreamPlaying(enums::SND_STR_MUSIC)) {
                        if (9 < this->sec_Section1055_0x3274) {
                            this->lastMusicChangeTime = timeGetTime();
                        }
                        this->sec_Section1055_0x3274 = 0;
                        this->currentSoundID_0x3278 = 0;
                    }
                    if (this->sec_Section1055_0x3274 != 0) {
                        return;
                    }
                }
                if (this->lastMusicChangeTime == 0) {
                    this->lastMusicChangeTime = timeGetTime();
                }
                if (this->sec_Section1055_0x3274 != 0) {
                    return;
                }

                if (timeGetTime() - this->lastMusicChangeTime
                    <= DAT_SFXDefinedData.MusicDelays[DAT_SoundEffectsHelperData1.musicDelayIndex]) {
                    return;
                }

                ++DAT_SoundEffectsHelperData1.musicDelayIndex;
                if (DAT_SoundEffectsHelperData1.musicDelayIndex >= 6) {
                    DAT_SoundEffectsHelperData1.musicDelayIndex = 0;
                }
                this->selectAndPlayMoodBasedMusic();
            } else {
                if (!DAT_GameCore.getAreWeInAInGameMenu()) {
                    return;
                }
                if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                    return;
                }

                int const battleLevelTemp = DAT_GameCore.battleLevel2 + 2500;
                int const previousBattleLevel2 = DAT_GameCore.battleLevel2;
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState != 5) {
                    if (0 < DAT_GameCore.battleLevel2) {
                        --DAT_GameCore.battleLevel2;
                    }
                    if (DAT_GameCore.battleLevel >= battleLevelTemp) {
                        this->playRandomMusic02(2);
                        DAT_GameCore.battleLevel2 = 0;
                    }
                } else {
                    if (DAT_GameCore.battleLevel2 < 50000) {
                        DAT_GameCore.battleLevel2++;
                    }
                }
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    if (DAT_GameCore.battleLevel < previousBattleLevel2) {
                        DAT_SoundSystemState.handleBattleEndMusicTransition();
                    }
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel != 0
                        && DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel == 2
                        && 30000 < timeGetTime() - DAT_SoundEffectsHelperData1.DAT_SomeSoundTime2) {
                        SEC_RNG.nextRandomNumber1();
                        int const randomNumber = SEC_RNG.currentNumber1 % 3;
                        if (randomNumber == 0) {
                            DAT_SoundEffectsHelperData1.battleMoodState = 1;
                        } else if (randomNumber == 1) {
                            DAT_SoundEffectsHelperData1.battleMoodState = 2;
                        } else {
                            DAT_SoundEffectsHelperData1.battleMoodState = 0;
                        }
                    }
                }

                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    return;
                }

                if (this->sec_Section1055_0x3274 != 0) {
                    if (!this->isSampleOrStreamPlaying(enums::SND_STR_MUSIC)) {
                        if (9 < this->sec_Section1055_0x3274) {
                            this->lastMusicChangeTime = timeGetTime();
                        }
                        this->sec_Section1055_0x3274 = 0;
                        this->currentSoundID_0x3278 = 0;
                    }
                    if (this->sec_Section1055_0x3274 != 0) {
                        return;
                    }
                }
                if (this->lastMusicChangeTime == 0) {
                    this->lastMusicChangeTime = timeGetTime();
                }
                if (this->sec_Section1055_0x3274 != 0) {
                    return;
                }

                if (timeGetTime() - this->lastMusicChangeTime
                    <= DAT_SFXDefinedData.MusicDelays[DAT_SoundEffectsHelperData1.musicDelayIndex]) {
                    return;
                }

                ++DAT_SoundEffectsHelperData1.musicDelayIndex;
                if (DAT_SoundEffectsHelperData1.musicDelayIndex >= 6) {
                    DAT_SoundEffectsHelperData1.musicDelayIndex = 0;
                }
                this->selectAndPlayMoodBasedMusic();
            }
        }

    }
}
}
