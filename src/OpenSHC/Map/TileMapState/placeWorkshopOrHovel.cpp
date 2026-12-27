#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00506F50
    // FUNCTION: STRONGHOLDCRUSADER 0x00506BD0
    void TileMapState::placeWorkshopOrHovel(int playerID, uint x, uint y, BuildingTypeShort buildingType,
        uint buildingSize, int variation, int averageHeight)
    {
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        DAT_BuildingsState.buildings[buildingID].hovelVisualStyle
            = DAT_GameState.playerDataArray[playerID].hovelCountUpToEight;
        if (buildingType == OpenSHC::Map::Buildings::BT_HOVEL) {
            DAT_GameState.playerDataArray[playerID].hovelCountUpToEight
                = (DAT_GameState.playerDataArray[playerID].hovelCountUpToEight + 1) % 7;
        }
        this->placedBuildingID = buildingID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (index < countof(DAT_BuildingsState.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = buildingID;
            index++;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
            && DAT_BuildingsState.buildings[buildingID].buildingTypeBasedEmployeeCount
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
