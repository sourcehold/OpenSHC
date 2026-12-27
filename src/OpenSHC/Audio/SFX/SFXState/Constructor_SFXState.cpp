#include "../SFXState.func.hpp"

#include "OpenSHC/Audio.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044ADA0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044AB70
        SFXState::SFXState()
        {
            for (int i = 0; i < 1000; ++i) {
                this->DAT_SoundStructures[i].scheduledPlayCounter = 0;
                this->DAT_SoundStructures[i].volumePercentage = 100;
                this->DAT_SoundStructures[i].samplePan = 64;
            }
            this->DAT_SFXCounter1 = 0;
            this->Constructor_SFXState_resetAmbientEventCounters();
            this->highestSFXCounter = 0;
            Audio::ResetGreatestLordGenieSpeechState();
        }

    }
}
}
