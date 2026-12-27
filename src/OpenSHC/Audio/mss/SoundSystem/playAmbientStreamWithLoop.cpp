#include "../SoundSystem.func.hpp"

#include "OpenSHC/Audio/MSS/SoundFlagsAndLoopCountBitwiseFlagEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B8D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B700
        void SoundSystem::playAmbientStreamWithLoop(char* param_1)
        {
            if (!this->isWaveOutOpen) {
                return;
            }
            if (this->isStreamActive[DAT_SFXDefinedData.tutorialSpeechStream]) {
                this->endSoundStream((SHC_SoundStream)DAT_SFXDefinedData.tutorialSpeechStream);
            }
            SHC_SoundStream const soundStream = (SHC_SoundStream)DAT_SFXDefinedData.tutorialSpeechStream;
            this->streamTargetVolume[3] = 100;
            this->streamTargetVolume[4] = 100;
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_UNUSED_EXTREME_AD) {
                this->playSoundStream(soundStream, param_1, 1);
            } else {
                this->playSoundStream(soundStream, param_1, FLAG_SOUND_LOWER_MUSIC_VOLUME | 1);
            }
        }
    }

}
}
