#include "../SoundSystem.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047C0F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047BF20
        void SoundSystem::queueNextBattleMusicSegment()
        {
            // the state is checked again inside because the first operand also leads here
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState != 5
                || (!DAT_GameCore.getAreWeInAInGameMenu()
                    && (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_SCENARIO_DESCRIPTION
                        || !DAT_GameCore.gameSuspended))) {
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                }
                return;
            }

            BOOLEnum shouldStartNewTrackUnk = TRUE;
            BOOLEnum segmentQueued = FALSE;
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel == 0) {
                switch (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel) {
                case 1:
                    segmentQueued = TRUE;
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        this->openSound(DAT_SFXDefinedData.Pointers[23].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[23].musicFile);
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    break;

                case 2:
                    segmentQueued = TRUE;
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    break;

                case 5:
                    segmentQueued = TRUE;
                    ++DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker;
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker > 2) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 1) {
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[27].musicFile);
                    }
                    break;
                }
            } else if (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel == 1) {
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled == 0) {
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        this->openSound(DAT_SFXDefinedData.Pointers[30].musicFile);
                    } else if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 1) {
                        this->openSound(DAT_SFXDefinedData.Pointers[31].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[31].musicFile);
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 5000;
                        }
                    }
                    ++DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker;
                    segmentQueued = TRUE;
                } else {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                    shouldStartNewTrackUnk = FALSE;
                }
            } else {
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled == 0) {
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        if (this->playingMusicID != 25) {
                            this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                            segmentQueued = TRUE;
                        }
                    } else {
                        if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker < 2) {
                            ++DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker;
                            if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 2) {
                                this->openSound(DAT_SFXDefinedData.Pointers[34].musicFile);
                            }
                            DAT_SoundEffectsHelperData1.currentBattleTrackID = 34;
                        } else {
                            int musicSetIndex = DAT_SoundEffectsHelperData1.currentBattleTrackID - 34;
                            int candidateCount = 0;
                            if (musicSetIndex < 0 || 7 < musicSetIndex) {
                                musicSetIndex = 0;
                            }

                            int candidateTrackIndices[20];
                            for (int i = 0; i < 8; ++i) {
                                if (musicSetIndex == i
                                    || DAT_SFXDefinedData.battleTrackTransitions[musicSetIndex][i] == 0) {
                                    continue;
                                }
                                if (i == 4) {
                                    candidateTrackIndices[candidateCount++] = i;
                                    candidateTrackIndices[candidateCount++] = i;
                                    candidateTrackIndices[candidateCount++] = i;
                                    candidateTrackIndices[candidateCount++] = i;
                                    candidateTrackIndices[candidateCount++] = i;
                                    candidateTrackIndices[candidateCount++] = i;
                                    continue;
                                }
                                int trackMoodUnk = DAT_SFXDefinedData.battleTrackMoods[i];
                                int battleMoodState = DAT_SoundEffectsHelperData1.battleMoodState;
                                if ((trackMoodUnk == 1 && trackMoodUnk == battleMoodState)
                                    || (trackMoodUnk == 2 && trackMoodUnk == battleMoodState)) {
                                    continue;
                                }
                                candidateTrackIndices[candidateCount++] = i;
                                if (battleMoodState == 1 && trackMoodUnk == 2) {
                                    candidateTrackIndices[candidateCount++] = i;
                                } else if (battleMoodState == 2 && trackMoodUnk == 1) {
                                    candidateTrackIndices[candidateCount++] = i;
                                }
                            }

                            int sfxIndex;
                            if (candidateCount == 0) {
                                sfxIndex = musicSetIndex + 34;
                            } else {
                                SEC_RNG.nextRandomNumber1();
                                sfxIndex = candidateTrackIndices[SEC_RNG.currentNumber1 % candidateCount] + 34;
                            }
                            this->openSound(DAT_SFXDefinedData.Pointers[sfxIndex].musicFile);
                            DAT_SoundEffectsHelperData1.currentBattleTrackID = sfxIndex;
                        }
                        segmentQueued = TRUE;
                    }
                } else {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                    shouldStartNewTrackUnk = FALSE;
                }
            }
            if (!segmentQueued) {
                if (this->nextMusicFileHandle != -1) {
                    DAT_SoundEffectsHelperData1.isMusicFileLocked = TRUE;
                    OS::_ucrt_close(this->nextMusicFileHandle);
                    this->nextMusicFileHandle = -1;
                    DAT_SoundEffectsHelperData1.isMusicFileLocked = FALSE;
                }
                if (shouldStartNewTrackUnk) {
                    if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 1) {
                        this->streamFlagsAndLoopCount[0] &= ~FLAG_SOUND_LOOP_COUNT_FIELD;
                    }
                    return;
                }
            }
            if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                ++this->streamFlagsAndLoopCount[0];
            }
        }

    }
}
}
