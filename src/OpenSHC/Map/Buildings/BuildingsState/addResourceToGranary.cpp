#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BC20
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BC10
        void BuildingsState::addResourceToGranary(ResourceType resourceType, int playerID, int amount)
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].owner == playerID
                    && this->buildings[buildingID].buildingType == BT_GRANARY) {
                    for (int space
                        = this->getResourceCountThatCanBeDeposited(buildingID, resourceType, Units::STRC_GRANARY_FOOD);
                        space != 0; --space) {
                        DAT_BuildingsState.addResourceToStockpile(
                            buildingID, this->buildings[buildingID].uid, resourceType, 1, Units::STRC_GRANARY_FOOD, 1);
                        amount -= 1;
                        if (amount == 0) {
                            return;
                        }
                    }
                }
            }
        }

    }
}
}
