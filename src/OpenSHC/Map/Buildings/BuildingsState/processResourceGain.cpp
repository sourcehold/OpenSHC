#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Game::Resources::ResourceType;
        using OpenSHC::Map::Buildings::BuildingLogicalState;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041C320
        // FUNCTION: STRONGHOLDCRUSADER 0x0041C310
        BOOLEnum BuildingsState::processResourceGain(int playerID, ResourceType resourceType, int amount)
        {
            if (this->getResourceSpace(playerID, resourceType) < amount) {
                return FALSE;
            }

            if (amount <= 0) {
                return TRUE;
            }
            BuildingType const storageType = this->getBuildingStorageTypeForResourceType(resourceType);
            if (storageType == BT_MANORHOUSE) {
                DAT_GameState.playerDataArray[playerID].currentResources[resourceType] += amount;
                return TRUE;
            }
            if (storageType == BT_ARMORY) {
                this->addResourceToArmory(resourceType, playerID, amount);
                return TRUE;
            }
            if (storageType == BT_GRANARY) {
                this->addResourceToGranary(resourceType, playerID, amount);
                this->countPlayerResources(playerID);
                return TRUE;
            }

            int n;
            // Fill up the stockpiles that already store this resource first. The test is the one getResourceSpace
            // uses for "can store this resource" (empty, or already holding it), and then skips the empty ones.
            for (int i = 1; i < this->maxBuildingsCount; ++i) {
                if (this->buildings[i].logicalState != BLS_NORMAL || this->buildings[i].owner != playerID
                    || this->buildings[i].buildingType != storageType) {
                    continue;
                }
                if (this->buildings[i].currentNumberOfResource == 0
                    || this->buildings[i].resources[resourceType] != 0) {
                    if (this->buildings[i].currentNumberOfResource == 0) {
                        continue;
                    }
                    if (this->buildings[i].resources[resourceType]
                        < DAT_BuildingDefinedData.StorageLimitResourceTypeArray[resourceType]) {
                        int const space = DAT_BuildingDefinedData.StorageLimitResourceTypeArray[resourceType]
                            - this->buildings[i].resources[resourceType];
                        for (n = 0; n < space; ++n) {
                            DAT_BuildingsState.addResourceToStockpile(i, this->buildings[i].uid, resourceType, 1,
                                DAT_BuildingDefinedData.StorageLimitResourceTypeArray[resourceType], 1);
                            --amount;
                            if (amount <= 0) {
                                return TRUE;
                            }
                        }
                    }
                }
            }
            // Then continue with the empty ones
            for (int i = 1; i < this->maxBuildingsCount; ++i) {
                if (this->buildings[i].logicalState != BLS_NORMAL || this->buildings[i].owner != playerID
                    || this->buildings[i].buildingType != storageType
                    || this->buildings[i].currentNumberOfResource != 0) {
                    continue;
                }
                int const space = DAT_BuildingDefinedData.StorageLimitResourceTypeArray[resourceType]
                    - this->buildings[i].resources[resourceType];
                for (n = 0; n < space; ++n) {
                    DAT_BuildingsState.addResourceToStockpile(i, this->buildings[i].uid, resourceType, 1,
                        DAT_BuildingDefinedData.StorageLimitResourceTypeArray[resourceType], 1);
                    --amount;
                    if (amount <= 0) {
                        return TRUE;
                    }
                }
            }
            this->countPlayerResources(playerID);
            return FALSE;
        }

    }
}
}
