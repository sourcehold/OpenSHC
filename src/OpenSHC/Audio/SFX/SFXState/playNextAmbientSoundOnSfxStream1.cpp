#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A320
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A0F0
        void SFXState::playNextAmbientSoundOnSfxStream1(AmbientSFXType ambientSoundIndexUnk)
        {
            if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SFX_1)) {
                return;
            }
            DAT_SoundSystemState.streamTargetVolume[1]
                = DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                      .wavVolumes[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex];
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_PICTURE
                || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_INTRO
                || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO) {
                DAT_SoundSystemState.streamTargetVolume[1] = 127;
            }
            if (ambientSoundIndexUnk == ASFXT_WATERFALL || ambientSoundIndexUnk == ASFXT_FIRE) {
                DAT_SoundSystemState.playSoundOnSfxStream1(
                    DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                        .ambientWavs[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex],
                    50);
            } else {
                DAT_SoundSystemState.playSoundOnceOnSfxStream1Uninterruptable(
                    DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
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
