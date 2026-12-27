// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SoundSystem.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047B660
        // FUNCTION: STRONGHOLDCRUSADER 0x0047B490
        void SoundSystem::openSound(char* filePath)
        {
            if (!this->isWaveOutOpen) {
                return;
            }

            strcpy(this->currentMusicFilename, filePath);
            if (!this->isMusicStopped) {
                DAT_SoundEffectsHelperData1.isMusicFileLocked = TRUE;
                if (this->nextMusicFileHandle != -1) {
                    OS::_ucrt_close(this->nextMusicFileHandle);
                }
                this->nextMusicFileHandle = OS::_ucrt_open(filePath, _O_BINARY, 0);
                DAT_SoundEffectsHelperData1.isMusicFileLocked = FALSE;
                return;
            }

            this->playMusicFileByName(filePath);
        }

    }
}
}
