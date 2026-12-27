#include "../SFXState.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A470
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A240
        int SFXState::getSoundVolumeForFilename(char const* soundFileName)
        {
            for (int _runCounter = 0; _runCounter < this->DAT_SoundTotalCount; ++_runCounter) {
                if (!OpenSHC::OS::__stricmp(soundFileName, this->DAT_SoundFileNamePointersArray[_runCounter])) {
                    return this->DAT_SoundVolumeArray[_runCounter];
                }
            }
            return 100;
        }

    }
}
}
