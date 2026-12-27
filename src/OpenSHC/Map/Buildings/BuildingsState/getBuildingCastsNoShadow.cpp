#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F430
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F420
        int BuildingsState::getBuildingCastsNoShadow(int buildingID)
        {
            return this->buildings[buildingID].castsNoShadow;
        }

    }
}
}
