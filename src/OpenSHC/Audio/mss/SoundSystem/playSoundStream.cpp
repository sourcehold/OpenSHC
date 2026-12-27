#include "../SoundSystem.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B230
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B060
        void SoundSystem::playSoundStream(
            SHC_SoundStream sndStreamIndex, char* filename, SoundFlagsAndLoopCount flagsAndLoopCount)
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            if (flagsAndLoopCount & FLAG_SOUND_INTERRUPT_CURRENT) {
                this->streamFlagsAndLoopCount[sndStreamIndex] = 1;
            }
            this->endSoundStream(sndStreamIndex);

            if (!this->isSoundEnabled || DAT_WindowAndDirectDraw.isNotProcessingInputEvents
                || !DAT_WindowAndDirectDraw.gameFocused || this->isStreamActive[sndStreamIndex]) {
                return;
            }

            if (sndStreamIndex == enums::SND_STR_MUSIC) {
                AIL_init_sample(this->musicSample);
                AIL_set_sample_type(this->musicSample, DIG_F_STEREO_16, 0);
                AIL_set_sample_playback_rate(this->musicSample, 22050);
                AIL_set_sample_pan(this->musicSample, 64);
                AIL_set_sample_volume(this->musicSample,
                    (this->streamVolume[sndStreamIndex] * this->streamTargetVolume[sndStreamIndex]) / 100);
                this->streamAppliedVolume[sndStreamIndex] = this->streamTargetVolume[sndStreamIndex];
                this->currentMusicFileHandle = OS::_ucrt_open(filename, _O_BINARY, 0);
                this->streamFlagsAndLoopCount[sndStreamIndex] = flagsAndLoopCount;
                this->isMusicStopped = 0;
                if (this->currentMusicFileHandle == -1) {
                    return;
                }
                this->refillMusicBuffer();
                this->refillMusicBuffer();
                this->isStreamActive[sndStreamIndex] = true;
                return;
            }

            this->streams[sndStreamIndex] = AIL_open_stream(this->digitalDriver, filename, 0);
            if (!this->streams[sndStreamIndex]) {
                return;
            }

            this->isStreamActive[sndStreamIndex] = true;
            this->streamFlagsAndLoopCount[sndStreamIndex] = flagsAndLoopCount;
            // "!sndStreamIndex" was required to get the full byte match. This might indicate that instead of using "0"
            // directly to refer to the first/music stream, the just negate the given stream index, which is always 0.
            // It might be a coincidence or the current re-implementation of this method lacks some other pattern, but
            // it works for now and could be something to consider should other behaviors like this show up.
            if ((flagsAndLoopCount & FLAG_SOUND_LOWER_MUSIC_VOLUME) && this->isStreamActive[!sndStreamIndex]) {
                AIL_set_sample_volume(this->musicSample,
                    this->streamVolume[!sndStreamIndex] * (this->streamTargetVolume[!sndStreamIndex] / 2) / 100);
                this->streamAppliedVolume[!sndStreamIndex] = this->streamTargetVolume[!sndStreamIndex] / 2;
            }
            if (flagsAndLoopCount & (FLAG_SOUND_INTERRUPT_CURRENT | FLAG_SOUND_UNINTERRUPTABLE)) {
                flagsAndLoopCount = 1;
            }
            AIL_set_stream_volume(this->streams[sndStreamIndex],
                (this->streamVolume[sndStreamIndex] * this->streamTargetVolume[sndStreamIndex]) / 100);
            this->streamAppliedVolume[sndStreamIndex] = this->streamTargetVolume[sndStreamIndex];
            AIL_set_stream_loop_count(this->streams[sndStreamIndex], flagsAndLoopCount & FLAG_SOUND_LOOP_COUNT_FIELD);
            AIL_start_stream(this->streams[sndStreamIndex]);
        }

    }
}
}
