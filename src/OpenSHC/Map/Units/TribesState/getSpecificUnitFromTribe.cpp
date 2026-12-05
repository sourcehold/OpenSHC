#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_00ee0fb4.hpp"
#include "OpenSHC/Globals/DAT_Tribe_HighestID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        /*
          An iterator over the tribe's members kept in two globals: the word index in
          DAT_Tribe_HighestID and the bit index in DAT_00ee0fb4. param_2 == 0 restarts it.
          The globals are written from the locals, which is why the restart and the
          per-word reset store a register (`xor ecx, ecx` then `mov [..], ecx`) while the
          wrap after the last bit stores an immediate.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00522410
        int TribesState::getSpecificUnitFromTribe(int tribeID, int param_2)
        {
            int wordIndex;
            int bitIndex;
            if (param_2 == 0) {
                wordIndex = this->tribes[tribeID].highestID;
                bitIndex = 0;
                DAT_Tribe_HighestID::instance = wordIndex;
                DAT_00ee0fb4::instance = bitIndex;
            } else {
                wordIndex = DAT_Tribe_HighestID::instance;
                bitIndex = DAT_00ee0fb4::instance;
            }
            for (; wordIndex < 200; wordIndex++) {
                short const bits = this->tribes[tribeID].unitSelectionBitMasked[wordIndex];
                if (bits != 0) {
                    for (; bitIndex < 16; bitIndex++) {
                        if ((1 << bitIndex) & (int)bits) {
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
                bitIndex = 0;
                DAT_00ee0fb4::instance = bitIndex;
            }
            return 0;
        }

    }
}
}
