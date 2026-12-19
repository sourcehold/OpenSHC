#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADER 0x0044A1B0
        void SFXState::playNextAmbientSoundOnSfxStream2(int ambientSoundIndexUnk)
        {
            if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SFX_2Unk)) {
                return;
            }
            DAT_SoundSystemState.streamTargetVolume[2]
                = DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                      .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex];
            if (ambientSoundIndexUnk == 5) {
                DAT_SoundSystemState.playSoundOnSfxStream2(
                    DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                        .ambientWavs[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex],
                    50);
            } else {
                DAT_SoundSystemState.playSoundOnceOnSfxStream2(DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                        .ambientWavs[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex]);
            }
            DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex++;
            if (DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex
                >= DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationCount) {
                DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex = 0;
            }
        }

    }
}
}
