#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ee0fd8.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DWORD_00ee0fd4.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005312D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00530EB0
    void Units::PlayStockpileIsFullWarning()
    {
        // guard of the function-local static holding the last warning time
        if (!(BOOLEnum_00ee0fd8 & TRUE)) {
            BOOLEnum_00ee0fd8 |= TRUE;
            DWORD_00ee0fd4 = timeGetTime() - 60000;
        }
        if (timeGetTime() - DWORD_00ee0fd4 <= 60000) {
            return;
        }
        // "The stockpile is full my lord"
        DAT_SFXState.playWAVSFX(s_placement_warning11_wav_005abbf0);
        DWORD_00ee0fd4 = timeGetTime() - SEC_RNG.currentNumber2 % 5000;
    }

}
}
