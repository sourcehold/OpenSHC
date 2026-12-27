// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_LastSpeechSFXFilename.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // TODO: Confirm: Seems to be for engineers speech, triggers on them and has switch for second campaign

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A4C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A290
        void SFXState::playUnitSpeechEffect(uint speechEffectID)
        {
            int soundVariantIndex = 0;
            if (speechEffectID > 39) {
                return;
            }

            int soundVariantCount = DAT_SpeechDefinedData.SpeechEffectPathArray[speechEffectID].variationCount;
            if (!soundVariantCount) {
                return;
            }
            if (1 < soundVariantCount) {
                soundVariantIndex = DAT_SpeechDefinedData.SpeechEffectPathArray[speechEffectID].variationCursor++;
                if (DAT_SpeechDefinedData.SpeechEffectPathArray[speechEffectID].variationCursor >= soundVariantCount) {
                    DAT_SpeechDefinedData.SpeechEffectPathArray[speechEffectID].variationCursor = 0;
                }
            }

            char fullSoundPath[64];
            if (DAT_GameCore.historicCampaignNumber == 2) {
                OS::_sprintf(fullSoundPath, s_fx_speech_s_005a4d68,
                    DAT_SpeechDefinedData.SpeechEffectPathArray[soundVariantIndex + speechEffectID].arabianSound);
            } else {
                OS::_sprintf(fullSoundPath, s_fx_speech_s_005a4d68,
                    DAT_SpeechDefinedData.SpeechEffectPathArray[soundVariantIndex + speechEffectID].europeanSound);
            }

            if (!OS::__stricmp(fullSoundPath, DAT_LastSpeechSFXFilename)) {
                if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_1)
                    || DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_2)) {
                    return;
                }
            }
            strcpy(DAT_LastSpeechSFXFilename, fullSoundPath);
            DAT_SoundSystemState.playSoundOnSpeechStream(fullSoundPath);
        }

    }
}
}
