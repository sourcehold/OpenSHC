#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041BD80
        // FUNCTION: STRONGHOLDCRUSADER 0x0041BD70
        void BuildingsState::processResourceLoss(int playerID, ResourceType resourceType, int amount, int param_4)
        {
            BOOLEnum foundStorage = FALSE;
            if (resourceType == 0) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                if (param_4 == 0) {
                    DAT_GameState.playerDataArray[playerID].startResources[resourceType] -= amount;
                }
                return;
            }
            BuildingType const storageType = this->getBuildingStorageTypeForResourceType(resourceType);
            if (storageType == BT_MANORHOUSE) {
                if (param_4 == 0) {
                    DAT_GameState.playerDataArray[playerID].currentResources[resourceType] -= amount;
                }
                return;
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != BLS_NORMAL) {
                    continue;
                }
                if (this->buildings[buildingID].buildingType != storageType
                    || this->buildings[buildingID].owner != playerID
                    || this->buildings[buildingID].resources[resourceType] <= 0) {
                    continue;
                }
                if (param_4 == 0) {
                    this->buildings[buildingID].previewResourceLoss = 0;
                }
                foundStorage = TRUE;
                if (this->buildings[buildingID].resources[resourceType] >= amount) {
                    if (param_4 != 0) {
                        this->buildings[buildingID].previewResourceLoss = amount;
                    } else {
                        this->buildings[buildingID].resources[resourceType] -= amount;
                        DAT_GameState.playerDataArray[playerID].currentResources[resourceType] -= amount;
                    }
                    amount = 0;
                } else {
                    amount -= this->buildings[buildingID].resources[resourceType];
                    if (param_4 != 0) {
                        this->buildings[buildingID].previewResourceLoss
                            = this->buildings[buildingID].resources[resourceType];
                    } else {
                        int const left = this->buildings[buildingID].resources[resourceType];
                        this->buildings[buildingID].resources[resourceType] = 0;
                        DAT_GameState.playerDataArray[playerID].currentResources[resourceType] -= left;
                    }
                }
                if (param_4 == 0) {
                    this->computeResourceSumForBuilding(buildingID);
                    this->countPlayerResources(playerID);
                }
                DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            }
            if (!foundStorage) {
                DAT_GameState.playerDataArray[playerID].currentResources[resourceType] = 0;
            }
        }

    }
}
}
