#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424710
        // FUNCTION: STRONGHOLDCRUSADER 0x00424700
        void SoundSystem::endSpeechStreamsAndResetLoopFlags()
        {
            this->streamFlagsAndLoopCount[4] = 0;
            this->streamFlagsAndLoopCount[3] = 0;
            this->endSoundStream(enums::SND_STR_SPEECH_1);
            this->endSoundStream(enums::SND_STR_SPEECH_2);
        }

    }
}
}
