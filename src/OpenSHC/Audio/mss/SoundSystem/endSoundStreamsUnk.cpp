#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/MSS/enums/SHC_SoundStream.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x00467830
        void SoundSystem::endSoundStreamsUnk()
        {
            this->endSoundStream(enums::SND_STR_SPEECH_1);
            this->endSoundStream(enums::SND_STR_SPEECH_2);
        }

    }
}
}
