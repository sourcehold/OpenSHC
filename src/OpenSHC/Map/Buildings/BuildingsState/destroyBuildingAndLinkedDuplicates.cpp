#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004219A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00421990
        void BuildingsState::destroyBuildingAndLinkedDuplicates(uint param_1)
        {
            this->buildings[param_1].logicalState = BLS_REMOVE;
            if (DAT_TileMapState.showNoRubbleWhenDestroyingBuilding == 0) {
                this->buildings[param_1].noRubble = 1;
            }
            if (this->buildings[param_1].buildingType == BT_SIGNPOST) {
                this->destroySignpostData(param_1);
            }
            int const linkedUID = this->buildings[param_1].uidWhenPlaced;
            this->deleteBuilding(param_1);
            if (linkedUID == 0) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 0;
                return;
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0
                    && this->buildings[buildingID].uidWhenPlaced == linkedUID) {
                    this->buildings[buildingID].logicalState = BLS_REMOVE;
                    if (DAT_TileMapState.showNoRubbleWhenDestroyingBuilding == 0) {
                        this->buildings[buildingID].noRubble = 1;
                    }
                    this->deleteBuilding(buildingID);
                }
            }
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 0;
        }

    }
}
}
