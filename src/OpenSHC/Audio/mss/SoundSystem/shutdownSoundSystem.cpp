#include "../SoundSystem.func.hpp"

#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A860
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A690
        void SoundSystem::shutdownSoundSystem()
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            DAT_BinkControlState.stopAllBinkPlayback();
            if (DAT_SFXDefinedData.SomeTimerIdentifier != UINT_MAX) {
                timeKillEvent(DAT_SFXDefinedData.SomeTimerIdentifier);
                timeEndPeriod(DAT_SoundEffectsHelperData1.timerResolution);
                DAT_SFXDefinedData.SomeTimerIdentifier = UINT_MAX;
            }
            for (int i = 0; i < 5; ++i) {
                this->streamFlagsAndLoopCount[i] = 0;
                this->endSoundStream((SHC_SoundStream)i);
            }
            for (int i = 1; i < 32; ++i) {
                AIL_end_sample(this->sample[i]);
                AIL_release_sample_handle(this->sample[i]);
            }
            for (int i = 1; i < this->nextSoundIndex; ++i) {
                if (this->soundFileData[i]) {
                    AIL_mem_free_lock(this->soundFileData[i]);
                }
            }
            AIL_mem_free_lock(this->musicBuffers[0]);
            AIL_mem_free_lock(this->musicBuffers[1]);
            AIL_release_sample_handle(this->musicSample);
            AIL_close_digital_driver(this->digitalDriver);
            AIL_shutdown();
            this->isWaveOutOpen = FALSE;
        }

    }
}
}
