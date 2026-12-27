// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_LastSpeechSFXFilename.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A7D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A5A0
        void SFXState::playSpeechSFXFile(char* filename)
        {
            if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_1)) {
                return;
            }
            if (DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_2)) {
                return;
            }
            strcpy(DAT_LastSpeechSFXFilename, filename);

            char _filePath[64];
            OS::_sprintf(_filePath, s_fx_speech_s_005a4d68, filename);
            DAT_SoundSystemState.playSoundOnSpeechStream(_filePath);
        }

    }
}
}
