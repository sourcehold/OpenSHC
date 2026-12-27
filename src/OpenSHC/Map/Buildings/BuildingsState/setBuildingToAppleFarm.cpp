#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F3E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F3D0
        void BuildingsState::setBuildingToAppleFarm(int buildingID)
        {
            this->buildings[buildingID].renderBlendStrength = 32;
        }

    }
}
}
