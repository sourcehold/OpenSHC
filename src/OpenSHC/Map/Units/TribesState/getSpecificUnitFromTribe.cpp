#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_00ee0fb4.hpp"
#include "OpenSHC/Globals/DAT_Tribe_HighestID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        /*
          An iterator over the tribe's members kept in two globals: the word index in
          DAT_Tribe_HighestID and the bit index in DAT_00ee0fb4. param_2 == 0 restarts it.
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522790
        // FUNCTION: STRONGHOLDCRUSADER 0x00522410
        int TribesState::getSpecificUnitFromTribe(int tribeID, int param_2)
        {
            int wordIndex;
            if (param_2 == 0) {
                wordIndex = this->tribes[tribeID].firstMemberWordIndex;
                DAT_Tribe_HighestID = wordIndex;
                DAT_00ee0fb4 = 0;
            } else {
                wordIndex = DAT_Tribe_HighestID;
            }
            for (; wordIndex < OPENSHC_UNIT_BITMASK_WORDS; wordIndex++) {
                short const bits = this->tribes[tribeID].unitSelectionBitMasked[wordIndex];
                if (bits != 0) {
                    for (int bitIndex = DAT_00ee0fb4; bitIndex < 16; bitIndex++) {
                        if ((1 << bitIndex) & (int)bits) {
                            DAT_00ee0fb4 = bitIndex + 1;
                            if (bitIndex + 1 == 16) {
                                DAT_Tribe_HighestID = wordIndex + 1;
                                DAT_00ee0fb4 = 0;
                                return wordIndex * 16 + bitIndex;
                            }
                            DAT_Tribe_HighestID = wordIndex;
                            return wordIndex * 16 + bitIndex;
                        }
                    }
                }
                DAT_00ee0fb4 = 0;
            }
            return 0;
        }

    }
}
}
