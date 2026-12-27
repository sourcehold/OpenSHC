#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A870
        // FUNCTION: STRONGHOLDCRUSADER 0x0041A860
        void BuildingsState::destroyBuildings(int playerID)
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0 && this->buildings[buildingID].owner == playerID) {
                    DAT_TileMapState.showNoRubbleWhenDestroyingBuilding
                        = DAT_BuildingDefinedData
                              .BuildingShowRubbleWhenDestroyed[this->buildings[buildingID].buildingType]
                        == 0;
                    DAT_BuildingsState.destroyBuilding(buildingID);
                }
            }
        }

    }
}
}
