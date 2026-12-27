#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00412370
    // FUNCTION: STRONGHOLDCRUSADER 0x00412360
    void Buildings::UpdateStockpile()
    {
        BOOLEnum resourceGiven = FALSE;
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        if (DAT_GameSynchronyState.currentGameMode != 0 && owner == DAT_GameState.mapAndTime.neutralKeepPlayerID) {
            return;
        }
        if ((DAT_GameCore.mapTimeInTicks & 3) != 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted != 0) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
            || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
            return;
        }
        if (DAT_GameState.playerDataArray[owner].goodsDeliveryDelay != 0) {
            return;
        }

        // Hand out one unit of each starting resource the stockpile has room for
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_WOOD] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_WOOD)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_WOOD] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_WOOD] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_WOOD] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_HOPS] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_HOPS)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_HOPS] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_HOPS] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_HOPS] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_STONE] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_STONE)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_STONE] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_STONE] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_STONE] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_IRON] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_IRON)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_IRON] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_IRON] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRON] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_PITCH] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_PITCH)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_PITCH] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_PITCH] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PITCH] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_WHEAT] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_WHEAT)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_WHEAT] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_WHEAT] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_WHEAT] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_ALE] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_ALE)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_ALE] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_ALE] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_ALE] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_FLOUR] > 0
            && DAT_BuildingsState.buildingHasSpaceForResource(
                DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_FLOUR)) {
            DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_FLOUR] += 1;
            DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_FLOUR] -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_FLOUR] += 1;
            DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID);
            DAT_GameState.playerDataArray[owner].hasInitialResourceRecievingStarted = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            resourceGiven = TRUE;
        }
        if (resourceGiven) {
            DAT_BuildingsState.countPlayerResources(owner);
        }
    }

}
}
