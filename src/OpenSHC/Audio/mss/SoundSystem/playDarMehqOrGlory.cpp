#include "../SoundSystem.func.hpp"

#include "OpenSHC/Globals/DAT_SFXDefinedData.hpp"
#include "OpenSHC/Globals/INT_00b95954.hpp"

namespace OpenSHC {
namespace Audio {
    namespace MSS {

        // FUNCTION: STRONGHOLDCRUSADER 0x0047A5E0
        void SoundSystem::playDarMehqOrGlory()
        {
            if (INT_00b95954 == 1) {
                this->openSound(DAT_SFXDefinedData.Pointers[38].musicFile);
                return;
            }
            if (this->sec_Section1055_0x3274 != 15) {
                this->setupVolumeAndSoundID(DE::SHCDE::MUSIC_TUNE_OFF);
                return;
            }
            this->openSound(DAT_SFXDefinedData.Pointers[16].musicFile);
            this->sec_Section1055_0x3274 = 0;
        }

    }
}
}
