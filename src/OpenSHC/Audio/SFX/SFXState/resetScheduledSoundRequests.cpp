#include "../SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A220
        // FUNCTION: STRONGHOLDCRUSADER 0x00449FF0
        void SFXState::resetScheduledSoundRequests()
        {
            for (int i = 0; i < DAT_SoundSystemState.nextSoundIndex + 1; ++i) {
                this->DAT_SoundStructures[i].scheduledPlayCounter = 0;
                this->DAT_SoundStructures[i].volumePercentage = 100;
                this->DAT_SoundStructures[i].samplePan = 64;
            }
            this->DAT_SFXCounter1 = 0;
        }

    }
}
}
