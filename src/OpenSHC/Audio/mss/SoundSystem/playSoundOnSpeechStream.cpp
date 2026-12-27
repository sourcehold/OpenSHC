#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B7C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B5F0
        void SoundSystem::playSoundOnSpeechStream(char* filename)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            if ((this->streamFlagsAndLoopCount[enums::SND_STR_SPEECH_1] & FLAG_SOUND_UNINTERRUPTABLE)
                && this->isSampleOrStreamPlaying(enums::SND_STR_SPEECH_1)) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL) {
                return;
            }
            ++DAT_SFXDefinedData.lastUsedSpeechStream;
            if (DAT_SFXDefinedData.lastUsedSpeechStream > 4) {
                DAT_SFXDefinedData.lastUsedSpeechStream = 3;
            }
            if (this->isStreamActive[DAT_SFXDefinedData.lastUsedSpeechStream]) {
                this->endSoundStream((SHC_SoundStream)DAT_SFXDefinedData.lastUsedSpeechStream);
            }
            SHC_SoundStream const speechStream = (SHC_SoundStream)DAT_SFXDefinedData.lastUsedSpeechStream;
            this->streamTargetVolume[3] = 100;
            this->streamTargetVolume[4] = 100;
            this->playSoundStream(speechStream, filename, 1);
            DAT_SoundSystemState.lastUsedSpeechStream = DAT_SFXDefinedData.lastUsedSpeechStream;
        }

    }
}
}
