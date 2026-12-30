// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_LastSpeechSFXFilename.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A730
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A500
        void SFXState::playOnSpeechSfxStream(char* filename)
        {
            if (!OS::__stricmp(filename, DAT_LastSpeechSFXFilename)) {
                if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_1)
                    || DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_2)) {
                    if (OS::__stricmp(filename, S_BUILDINGWRECK_01_WAV_005A4D78)) {
                        return;
                    }
                }
            }
            strcpy(DAT_LastSpeechSFXFilename, filename);

            char fullSoundPath[64];
            OS::_sprintf(fullSoundPath, S_FX_SPEECH_S_005A4D68, filename);
            DAT_SoundSystemState.playSpeechSfx(fullSoundPath);
        }

    }
}
}
