#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/mss.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

// not using copied helper
#undef AIL_startup

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047C5D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047C400
        void SoundSystem::initMiles()
        {
            AIL_set_redist_directory(s_miles_005a6cfc);
            MSS::RegisterMilesAILShutdown();
            AIL_startup();
            DAT_SoundEffectsHelperData1.SND_Waveformat.wFormatTag = WAVE_FORMAT_PCM;
            DAT_SoundEffectsHelperData1.SND_Waveformat.nChannels = 2;
            DAT_SoundEffectsHelperData1.SND_Waveformat.nSamplesPerSec = 44100;
            DAT_SoundEffectsHelperData1.SND_Waveformat.nAvgBytesPerSec = 176400;
            DAT_SoundEffectsHelperData1.SND_Waveformat.nBlockAlign = 4;
            DAT_SoundEffectsHelperData1.SND_Waveformat.wBitsPerSample = 16;
            BOOL const _waveOpenErrorUnk
                = AIL_waveOutOpen(&this->digitalDriver, 0, -1, &DAT_SoundEffectsHelperData1.SND_Waveformat);
            if (_waveOpenErrorUnk == AIL_NO_ERROR) {
                this->isWaveOutOpen = TRUE;
            } else {
                this->isWaveOutOpen = FALSE;
            }
            if (!this->isWaveOutOpen) {
                return;
            }

            DAT_BinkControlState.zeroBinkPtrAndLoadBinkSoundSystem(this->digitalDriver);
            this->isStreamActive[0] = 0;
            this->isStreamActive[1] = 0;
            this->isStreamActive[2] = 0;
            this->isStreamActive[3] = 0;
            this->isStreamActive[4] = 0;
            for (int i = 0; i < 32; ++i) {
                this->sample[i] = AIL_allocate_sample_handle(this->digitalDriver);
                this->sampleSoundIndex[i] = 0;
            }
            this->nextSoundIndex = 1;
            for (int i = 0; i < 1000; ++i) {
                this->soundSampleSlot[i] = -1;
            }
            this->musicVolumePercent = 100;
            this->musicFadeState = 0;
            this->musicSample = AIL_allocate_sample_handle(this->digitalDriver);
            this->musicBufferSize = AIL_minimum_sample_buffer_size(this->digitalDriver, 22050, DIG_F_STEREO_16);
            if (this->musicBufferSize < 65536) {
                this->musicBufferSize = 65536;
            }
            this->musicBuffers[0] = AIL_mem_alloc_lock(this->musicBufferSize);
            this->musicBuffers[1] = AIL_mem_alloc_lock(this->musicBufferSize);
            this->currentMusicFileHandle = -1;
            this->nextMusicFileHandle = -1;
            this->pendingMusicID = -1;
            this->playingMusicID = 0;
            this->lastMusicChangeTime = 0;

            timecaps_tag _timeCaps;
            MMRESULT const _err = timeGetDevCaps(&_timeCaps, sizeof(timecaps_tag));
            if (_err != MMSYSERR_NOERROR) {
                return;
            }
            unsigned int const uPeriod = min(max(_timeCaps.wPeriodMin, 10), _timeCaps.wPeriodMax);
            DAT_SoundEffectsHelperData1.timerResolution = uPeriod;
            timeBeginPeriod(uPeriod);
            DAT_SFXDefinedData.SomeTimerIdentifier = timeSetEvent(50, uPeriod, &MSS::SndSystemTimeCallback, 0, 1);
        }

    }
}
}
