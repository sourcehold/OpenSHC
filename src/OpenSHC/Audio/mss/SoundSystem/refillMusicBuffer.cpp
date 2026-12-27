#include "../SoundSystem.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A960
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A790
        void SoundSystem::refillMusicBuffer()
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            if (!this->digitalDriver) {
                return;
            }

            int const _buffNum = AIL_sample_buffer_ready(this->musicSample);
            if (_buffNum == -1) {
                return;
            }

            int readFileBytes
                = OS::_ucrt_read(this->currentMusicFileHandle, this->musicBuffers[_buffNum], this->musicBufferSize);

            // if the buffer is not completely filled, it seems to go through potential options to fill it
            if (this->musicBufferSize != readFileBytes) {
                this->queueNextBattleMusicSegment();

                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_PICTURE
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_INTRO
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_SCENARIO_DESCRIPTION) {
                    if (this->playingMusicID == 50) {
                        this->openSound(DAT_SFXDefinedData.Pointers[72].musicFile);
                    } else if (this->playingMusicID == 72) {
                        this->openSound(DAT_SFXDefinedData.Pointers[50].musicFile);
                    }
                }

                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_CREDITS) {
                    this->playDarMehqOrGlory();
                }

                if (this->playingMusicID >= 73) {
                    if (this->playingMusicID >= 97) {
                        if (0 < DAT_SoundEffectsHelperData1.fluteTracksRemaining) {
                            int _selection;
                            for (int i = 0; i < 16; ++i) {
                                /* this call is in a different thread! */
                                SEC_RNG.nextRandomNumber1();
                                _selection = SEC_RNG.currentNumber1 % 19;
                                if (_selection != DAT_SoundEffectsHelperData1.currentFluteTrack)
                                    break;
                            }
                            DAT_SoundEffectsHelperData1.currentFluteTrack = _selection;
                            this->openSound(DAT_SFXDefinedData.Pointers[_selection + 97].musicFile);
                            --DAT_SoundEffectsHelperData1.fluteTracksRemaining;
                            if (DAT_SoundEffectsHelperData1.fluteTracksRemaining > 3) {
                                DAT_SoundEffectsHelperData1.fluteTracksRemaining = 0;
                            }
                        }
                    } else {
                        if (0 < DAT_SoundEffectsHelperData1.oudTracksRemaining) {
                            int _selection;
                            for (int i = 0; i < 16; ++i) {
                                SEC_RNG.nextRandomNumber1();
                                _selection = SEC_RNG.currentNumber1 % 24;
                                if (_selection != DAT_SoundEffectsHelperData1.currentOudTrack)
                                    break;
                            }
                            DAT_SoundEffectsHelperData1.currentOudTrack = _selection;
                            this->openSound(DAT_SFXDefinedData.Pointers[_selection + 73].musicFile);
                            DAT_SoundEffectsHelperData1.oudTracksRemaining += -1;
                            if (DAT_SoundEffectsHelperData1.oudTracksRemaining > 3) {
                                DAT_SoundEffectsHelperData1.oudTracksRemaining = 0;
                            }
                        }
                    }
                }

                if (this->nextMusicFileHandle != -1) {
                    OS::_ucrt_close(this->currentMusicFileHandle);
                    this->currentMusicFileHandle = this->nextMusicFileHandle;
                    this->nextMusicFileHandle = -1;
                    readFileBytes += OS::_ucrt_read(this->currentMusicFileHandle,
                        (void*)((int)this->musicBuffers[_buffNum] + readFileBytes),
                        this->musicBufferSize - readFileBytes);
                } else if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 1) {
                    this->stopMusicPlayback();
                    return;
                } else if ((this->streamFlagsAndLoopCount[0] & FLAG_SOUND_LOOP_COUNT_FIELD) == 0) {
                    OS::_ucrt_lseek(this->currentMusicFileHandle, 0, FILE_BEGIN);
                    readFileBytes += OS::_ucrt_read(this->currentMusicFileHandle,
                        (void*)((int)this->musicBuffers[_buffNum] + readFileBytes),
                        this->musicBufferSize - readFileBytes);
                }
            }
            AIL_load_sample_buffer(this->musicSample, _buffNum, this->musicBuffers[_buffNum], readFileBytes);
        }

    }
}
}
