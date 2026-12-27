#include "../TileMapState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005085D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00508250
    void TileMapState::placeQuarry(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int index = 0;
        int uid = DAT_GameCore.uniqueGameObjectTracker;
        int quarryID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        this->placedBuildingID = quarryID;
        DAT_BuildingsState.buildings[quarryID].uidWhenPlaced = uid;

        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            index++;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = quarryID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(quarryID);
        this->updatePathLinkagesForBuilding(quarryID);

        for (int attempt = 1; attempt < 10; attempt++) {
            DAT_BuildingsState.findQuarryPileLocation(
                playerID, x, y, buildingSize, 2, attempt, OpenSHC::Map::M_MAPPER_QUARRYPILE);
            if (this->buildingPlacementFail == FALSE) {
                break;
            }
        }
        if (this->buildingPlacementFail != FALSE) {
            return;
        }

        x += DAT_BuildingsState.DAT_TempXOffset;
        y += DAT_BuildingsState.DAT_TempYOffset;
        int tileIndex = 0;
        int lowest = 1000;
        int highest = 0;
        do {
            this->getBuildingSizeIndexMappingData(tileIndex, 2);
            int tileHeight
                = this->HeightLayer[DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x
                    + this->buildingX];
            if (tileHeight > highest) {
                highest = tileHeight;
            }
            if (tileHeight < lowest) {
                lowest = tileHeight;
            }
            tileIndex++;
        } while (tileIndex < this->constructionTileCount);
        averageHeight = (highest - lowest) / 2 + lowest;

        tileIndex = 0;
        int pileID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, OpenSHC::Map::Buildings::BT_QUARRYSTOCKPILE, 2, playerID, variation);
        DAT_AIVState.incrementStructureHeatMapTile(x, y);
        DAT_BuildingsState.buildings[pileID].uidWhenPlaced = uid;
        DAT_BuildingsState.buildings[quarryID].quarryStockpileID = pileID;
        do {
            this->getBuildingSizeIndexMappingData(tileIndex, 2);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            this->resetTileAndClearMoat(tile);
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = pileID;
            tileIndex++;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        } while (tileIndex < this->constructionTileCount);
        this->setMiscDisplayLayer(pileID);
        this->updatePathLinkagesForBuilding(pileID);

        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
            && DAT_BuildingsState.buildings[pileID].buildingTypeBasedEmployeeCount
                > DAT_GameState.playerDataArray[playerID].availablePeasantsAtFire
            && (DAT_GameState.playerDataArray[playerID].populationCap
                    <= DAT_GameState.playerDataArray[playerID].currentPopulation
                || DAT_GameState.playerDataArray[playerID].popularity < PSWN_MIN_POPULARITY)) {
            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                1, OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, 1, 0, 100, 6000);
        }
    }

}
}
