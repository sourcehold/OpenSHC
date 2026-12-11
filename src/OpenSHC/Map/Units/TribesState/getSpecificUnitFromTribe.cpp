#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_00ee0fb4.hpp"
#include "OpenSHC/Globals/DAT_Tribe_HighestID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522410
        int TribesState::getSpecificUnitFromTribe(int tribeID, int iterationIndex)
        {
            int wordIndex;
            if (iterationIndex == 0) {
                wordIndex = this->tribes[tribeID].highestID;
                DAT_Tribe_HighestID::instance = wordIndex;
                DAT_00ee0fb4::instance = 0;
            } else {
                wordIndex = DAT_Tribe_HighestID::instance;
            }
            for (; wordIndex < countof(this->tribes[tribeID].unitSelectionBitMasked); wordIndex++) {
                short const bits = this->tribes[tribeID].unitSelectionBitMasked[wordIndex];
                if (bits != 0) {
                    for (int bitIndex = DAT_00ee0fb4::instance; bitIndex < 16; bitIndex++) {
                        if ((1 << bitIndex) & bits) {
                            DAT_00ee0fb4::instance = bitIndex + 1;
                            if (bitIndex + 1 == 16) {
                                DAT_Tribe_HighestID::instance = wordIndex + 1;
                                DAT_00ee0fb4::instance = 0;
                                return wordIndex * 16 + bitIndex;
                            }
                            DAT_Tribe_HighestID::instance = wordIndex;
                            return wordIndex * 16 + bitIndex;
                        }
                    }
                }
                DAT_00ee0fb4::instance = 0;
            }
            return 0;
        }

    }
}
}
