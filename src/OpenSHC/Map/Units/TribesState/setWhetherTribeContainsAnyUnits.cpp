#include "../TribesState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005224E0
        int TribesState::setWhetherTribeContainsAnyUnits(int tribeID)
        {
            int i = 0;
            for (; i < OPENSHC_UNIT_BITMASK_WORDS; ++i) {
                if (this->tribes[tribeID].unitSelectionBitMasked[i] != 0) {
                    this->tribes[tribeID].firstMemberWordIndex = i;
                    break;
                }
            }
            return i;
        }

    }
}
}
