#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BB40
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BB30
        BOOLEnum BuildingsState::addResourceToStockpile(int buildingID, int buildingUID, ResourceType resourceType,
            int amount, int maxCapacity, int recomputeResources)
        {
            int const owner = this->buildings[buildingID].owner;
            int const newAmount = this->buildings[buildingID].resources[resourceType] + amount;
            if (this->buildings[buildingID].uid != buildingUID) {
                return FALSE;
            }
            if (maxCapacity == 0) {
                this->buildings[buildingID].resources[resourceType] = 0;
                return FALSE;
            }
            if (newAmount < 0) {
                return FALSE;
            }
            if (newAmount > maxCapacity) {
                return FALSE;
            }
            if (recomputeResources == 0) {
                return TRUE;
            }
            this->buildings[buildingID].resources[resourceType] = newAmount;
            int const buildingType = this->buildings[buildingID].buildingType;
            if (buildingType >= BT_STOCKPILE && (buildingType <= BT_ARMORY || buildingType == BT_GRANARY)) {
                DAT_GameState.playerDataArray[owner].currentResources[resourceType] += amount;
            }
            this->extendResourceCountdownForPlayerBuildingsOfType(
                (BuildingType)this->buildings[buildingID].buildingType, 600,
                DAT_GameSynchronyState.currentPlayerSlotID);
            this->computeResourceSumForBuilding(buildingID);
            this->countPlayerResources(owner);
            DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            return TRUE;
        }

    }
}
}
