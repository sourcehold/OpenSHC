#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // inline: the functions that see this body load `this` again behind a call of it, as the original does
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00409340
        // FUNCTION: STRONGHOLDCRUSADER 0x00409330
        HEADER_INLINE int BuildingsState::getBuildingResourceAmountByUid(
            int buildingID, int buildingUID, ResourceType resourceType)
        {
            if (this->buildings[buildingID].uid != buildingUID) {
                return 0;
            }
            return this->buildings[buildingID].resources[resourceType];
        }

    }
}
}
