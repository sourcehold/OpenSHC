#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Enums/TribeState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522710
        // FUNCTION: STRONGHOLDCRUSADER 0x00522390
        int TribesState::getUnitIDForIndexInTribe(int tribeID, int unitSelectionIndex)
        {
            int count = 0;
            if (this->tribes[tribeID].tribeState != Map::Enums::TS_ACTIVE) {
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
