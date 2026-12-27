#include "../BinkControlClass.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00408E80
        // FUNCTION: STRONGHOLDCRUSADER 0x00408E70
        void BinkControlClass::setBinkSndStreamAndStartTime(int binkObjIndex, SHC_SoundStream soundStreamIndexUnk)
        {
            if ((DAT_SoundSystemState.isWaveOutOpen) && (DAT_SoundSystemState.isSoundEnabled != 0)) {
                this->soundStreamIndex[binkObjIndex] = soundStreamIndexUnk;
                this->startTime[binkObjIndex] = timeGetTime();
            }
        }

    }
}
}
