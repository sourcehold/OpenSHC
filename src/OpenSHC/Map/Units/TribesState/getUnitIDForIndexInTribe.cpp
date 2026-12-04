#include "../TribesState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        /*
          Two separate early returns: the original pushes ebx/esi/ebp only after the
          tribe-state test (one `pop edi; ret` for that exit), which a combined
          `state == 2 && index < size` guard does not give.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00522390
        int TribesState::getUnitIDForIndexInTribe(int tribeID, int unitSelectionIndex)
        {
            int count = 0;
            if (this->tribes[tribeID].tribeState != 2) {
                return 0;
            }
            if (unitSelectionIndex >= this->tribes[tribeID].size) {
                return 0;
            }
            for (int wordIndex = 0; wordIndex < countof(this->tribes[tribeID].unitSelectionBitMasked); wordIndex++) {
                short const bits = this->tribes[tribeID].unitSelectionBitMasked[wordIndex];
                if (bits == 0) {
                    continue;
                }
                for (int bitIndex = 0; bitIndex < 16; bitIndex++) {
                    if (((1 << bitIndex) & bits) == 0) {
                        continue;
                    }
                    if (count == unitSelectionIndex) {
                        return wordIndex * 16 + bitIndex;
                    }
                    count++;
                }
            }
            return 0;
        }

    }
}
}
