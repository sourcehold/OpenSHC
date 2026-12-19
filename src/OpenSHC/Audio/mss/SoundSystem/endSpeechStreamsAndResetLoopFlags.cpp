#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"
#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x00424700
        void SoundSystem::endSpeechStreamsAndResetLoopFlags()
        {
            this->streamFlagsUnkAndLoopCount_0x34[4] = 0;
            this->streamFlagsUnkAndLoopCount_0x34[3] = 0;
            this->endSoundStream(enums::SND_STR_SPEECH_1);
            this->endSoundStream(enums::SND_STR_SPEECH_2);
        }

    }
}
}
