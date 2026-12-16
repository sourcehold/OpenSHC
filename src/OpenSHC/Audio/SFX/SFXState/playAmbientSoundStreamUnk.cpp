#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADER 0x0044A0F0
        void SFXState::playAmbientSoundStreamUnk(AmbientSFXType ambientSoundIndexUnk)
        {
            if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SFX_1Unk)) {
                return;
            }
            DAT_SoundSystemState.streamFileVolumeNextUnk_0x48[1]
                = DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                      .volumeUnk_0x28[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex];
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_PICTURE
                || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_INTRO
                || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO) {
                DAT_SoundSystemState.streamFileVolumeNextUnk_0x48[1] = 127;
            }
            if (ambientSoundIndexUnk == ASFXT_BATTLE_OR_INTENSE || ambientSoundIndexUnk == ASFXT_HEAVY) {
                DAT_SoundSystemState.playOnSfx1SoundStreamUnk(
                    DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                        .ambientWavs_0x8[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex],
                    50);
            } else {
                DAT_SoundSystemState.playOnSfx1SoundStreamOnceOrOnRepeatUnk(
                    DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk]
                        .ambientWavs_0x8[DAT_SpeechDefinedData.AmbientSounds[ambientSoundIndexUnk].variationIndex]);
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
