// Best raw score kept for SHC_3BB0A8C1_0x0047BF20 queueNextBattleMusicSegment: 97.5% (reccmp, build of 41ca297ef6),
// source as of 41ca297ef6 (src/OpenSHC/Audio/mss/SoundSystem/queueNextBattleMusicSegment.cpp). Replaced in the commit that added this
// file by one test for both early returns (raw 89.8, kind 0.9777 -> 0.9847, delta 2 -> 1). Not built: see status/best-raw/README.md.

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

        // FUNCTION: STRONGHOLDCRUSADER 0x0047BF20
        void SoundSystem::queueNextBattleMusicSegment()
        {
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState != 5) {
                return;
            }

            // NOTE: Current state has a mismatch with the bytes of this condition: The following early return is
            //   directly placed under it. So resolve this, one can move the first early return inside this if as or,
            //   which will produce the proper code for this position, but messes with the rest of the function in such
            //   a way that is produces a lower match. Due to the amount of time already spend, the function is kept in
            //   this state and maybe one day tackled again when the last once are cleaned up.
            if (!DAT_GameCore.getAreWeInAInGameMenu()
                && (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_SCENARIO_DESCRIPTION
                    || !DAT_GameCore.gameSuspended)) {
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                }
                return;
            }

            BOOLEnum shouldStartNewTrackUnk = TRUE;
            if (DAT_SoundEffectsHelperData1.SEC_Section1079.troopValueLevel == 0) {
                switch (DAT_SoundEffectsHelperData1.SEC_Section1079.volumeLevel) {
                case 1:
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        this->openSound(DAT_SFXDefinedData.Pointers[23].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[23].musicFile);
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                        ++this->streamFlagsAndLoopCount[0];
                    }
                    return;

                case 2:
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                        ++this->streamFlagsAndLoopCount[0];
                    }
                    return;

                case 5:
                    ++DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker;
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker > 2) {
                        DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker = 1;
                        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                            DAT_GameCore.battleLevel2 += 2000;
                        }
                    }
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 1) {
                        this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                        if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                            ++this->streamFlagsAndLoopCount[0];
                        }
                    } else {
                        this->openSound(DAT_SFXDefinedData.Pointers[27].musicFile);
                        if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                            ++this->streamFlagsAndLoopCount[0];
                        }
                    }
                    return;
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
                    if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                        ++this->streamFlagsAndLoopCount[0];
                    }
                    return;
                }
                DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                shouldStartNewTrackUnk = FALSE;
            } else {
                if (DAT_SoundEffectsHelperData1.SEC_Section1079.battleEndHandled == 0) {
                    if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicTracker == 0) {
                        if (this->playingMusicID != 25) {
                            this->openSound(DAT_SFXDefinedData.Pointers[25].musicFile);
                            if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                                ++this->streamFlagsAndLoopCount[0];
                            }
                            return;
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
                        if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                            ++this->streamFlagsAndLoopCount[0];
                        }
                        return;
                    }
                } else {
                    DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
                    shouldStartNewTrackUnk = FALSE;
                }
            }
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
            } else {
                if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                    ++this->streamFlagsAndLoopCount[0];
                }
            }
        }

    }
}
}
