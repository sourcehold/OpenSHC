#ifdef OPENSHC_EXTREME
#include "../Tribes.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // Crusader Extreme's maps before version 171 hold each tribe with the original's bitmask of 200 words: the
        // 322 bytes after it move up by the 850 bytes the bitmask grew, and the bitmask's new words are empty.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524230
        void Tribes::UpgradeMapTribesStateVersionTo_171()
        {
            byte tail[1000];
            for (int tribeID = 1; tribeID < OPENSHC_MAX_TRIBES; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    // the tail of the old record begins where the original's bitmask ends
                    byte* const oldTail = (byte*)&DAT_TribesState.tribes[tribeID]
                                              .unitSelectionBitMasked[OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL];
                    DAT_LowLevelMemory.copyData(322, oldTail, tail);
                    DAT_LowLevelMemory.fillMemory_IntegerValue(850, 0, oldTail);
                    DAT_LowLevelMemory.copyData(322, tail, oldTail + 850);
                }
            }
        }

    }
}
}
#endif
