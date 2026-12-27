#include "../SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479E50
        // FUNCTION: STRONGHOLDCRUSADER 0x00479C80
        void SoundSystem::assignFreeSampleSlotToSound(int soundIndex)
        {
            if (this->soundSampleSlot[soundIndex] >= 0) {
                return;
            }

            DAT_SoundEffectsHelperData1.usedSampleCount = 0;

            for (int i = 1; i < 32; ++i) {
                if (this->sampleSoundIndex[i]) {
                    ++DAT_SoundEffectsHelperData1.usedSampleCount;
                }
            }

            for (int i = 1; i < 32; ++i) {
                if (this->sampleSoundIndex[i]) {
                    continue;
                }
                this->sampleSoundIndex[i] = soundIndex;
                this->soundSampleSlot[soundIndex] = i;
                return;
            }
        }

    }
}
}
