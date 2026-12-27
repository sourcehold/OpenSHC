#include "../TribesState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525F80
        // FUNCTION: STRONGHOLDCRUSADER 0x00525B70
        int TribesState::popUnitFromTribe(int tribeID)
        {
            int const unitID = this->getUnitIDForIndexInTribe(tribeID, 0);
            if (unitID != 0) {
                this->removeUnitFromTribe(unitID, tribeID);
            }
            return unitID;
        }

    }
}
}
