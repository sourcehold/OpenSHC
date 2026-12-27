#include "../SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/INT_00b95954.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047A7B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047A5E0
        void SoundSystem::playDarMehqOrGlory()
        {
            if (INT_00b95954 == 1) {
                this->openSound(DAT_SFXDefinedData.Pointers[38].musicFile);
                return;
            }
            if (this->playingMusicID != 15) {
                this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_OFF);
                return;
            }
            this->openSound(DAT_SFXDefinedData.Pointers[16].musicFile);
            this->playingMusicID = 0;
        }

    }
}
}
