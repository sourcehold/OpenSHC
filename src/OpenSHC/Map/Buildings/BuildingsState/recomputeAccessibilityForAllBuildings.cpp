#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424230
        // FUNCTION: STRONGHOLDCRUSADER 0x00424220
        void BuildingsState::recomputeAccessibilityForAllBuildings()
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0
                    && this->buildings[buildingID].logicalState != BLS_REMOVE) {
                    DAT_BuildingsState.buildingIsAccessible(buildingID, 0);
                }
            }
        }

    }
}
}
