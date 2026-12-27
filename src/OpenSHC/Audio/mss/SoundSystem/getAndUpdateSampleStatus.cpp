#include "../SoundSystem.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479F60
        // FUNCTION: STRONGHOLDCRUSADER 0x00479D90
        BOOLEnum SoundSystem::getAndUpdateSampleStatus(int soundIndex)
        {
            if (!this->isWaveOutOpen) {
                return FALSE;
            }
            if (this->soundSampleSlot[soundIndex] < 0) {
                return FALSE;
            }

            unsigned int const status = AIL_sample_status(this->sample[this->soundSampleSlot[soundIndex]]);
            if (status == SMP_PLAYING) {
                return TRUE;
            }

            this->sampleSoundIndex[this->soundSampleSlot[soundIndex]] = 0;
            this->soundSampleSlot[soundIndex] = -1;
            return FALSE;
        }

    }
}
}
