#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521590
        // FUNCTION: STRONGHOLDCRUSADER 0x00521210
        void TribesState::reassignActiveTribesOwner(int fromPlayerID, int toPlayerID)
        {
            for (int i = 1; i < OPENSHC_MAX_TRIBES; ++i) {
                if (DAT_TribesState.tribes[i].tribeState == 2 && DAT_TribesState.tribes[i].owner == fromPlayerID) {
                    DAT_TribesState.tribes[i].owner = toPlayerID;
                }
            }
        }

    }
}
}
