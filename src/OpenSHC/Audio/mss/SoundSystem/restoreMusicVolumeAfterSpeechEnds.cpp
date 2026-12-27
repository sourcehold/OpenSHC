#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/mss/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // NOTE:
        // This functions seems to reset the 0 indexed stream, most likely the music stream
        // Index 3 seems to be general NPC voices (at least)
        // Assumption:
        // The tested flag here ("FLAG_SOUND_LOWER_MUSIC_VOLUME" currently) might indicate that playing this sample
        // should lower the music volume, or that the music volume is currently lowered

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479D40
        // FUNCTION: STRONGHOLDCRUSADER 0x00479B70
        void SoundSystem::restoreMusicVolumeAfterSpeechEnds()
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            if (this->streamFlagsAndLoopCount[3] & FLAG_SOUND_LOWER_MUSIC_VOLUME && this->isStreamActive[3]
                && AIL_stream_status(this->streams[3]) != SMP_PLAYING) {
                this->streamFlagsAndLoopCount[3] &= ~FLAG_SOUND_LOWER_MUSIC_VOLUME;
                AIL_set_sample_volume(this->musicSample, (this->streamVolume[0] * this->streamTargetVolume[0]) / 100);
            }
            if (this->streamFlagsAndLoopCount[4] & FLAG_SOUND_LOWER_MUSIC_VOLUME && this->isStreamActive[4]
                && AIL_stream_status(this->streams[4]) != SMP_PLAYING) {
                this->streamFlagsAndLoopCount[4] &= ~FLAG_SOUND_LOWER_MUSIC_VOLUME;
                AIL_set_sample_volume(this->musicSample, (this->streamVolume[0] * this->streamTargetVolume[0]) / 100);
            }
        }

    }
}
}
