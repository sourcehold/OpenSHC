#include "../BinkControlClass.func.hpp"

#include "OpenSHC/Rendering.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Rendering {
    namespace Bink {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00408E40
        // FUNCTION: STRONGHOLDCRUSADER 0x00408E30
        void BinkControlClass::stopBinkPlayback(int binkObjIndex)
        {
            if (this->binkObjPtrArray[binkObjIndex] != NULL) {
                BinkClose(this->binkObjPtrArray[binkObjIndex]);
                this->binkObjPtrArray[binkObjIndex] = NULL;
                if (binkObjIndex == 1) {
                    DAT_GameCore.isBinkVideoPlaying = 0;
                    DAT_GameCore.countdown = binkObjIndex;
                }
            }
        }

    }
}
}
