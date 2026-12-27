#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00515540
    // FUNCTION: STRONGHOLDCRUSADER 0x005151C0
    void TileMapState::placeHopfarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int index = 0;
        int const buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, 3, playerID, variation);
        this->placedBuildingID = buildingID;
        this->markBuildingFootprintFlag(x, y, 9);
        int const layout = DAT_GameState.playerDataArray[playerID].hopFarmVariation;
        for (int i = 0; i < countof(DAT_TerrainDefinedData.HopFarmProperty1[0]); i++) {
            DAT_BuildingsState.buildings[buildingID].tileRefs[i]
                = DAT_ViewportRenderState.translationMatrix[DAT_TerrainDefinedData.HopFarmProperty1[layout][i].y + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.HopFarmProperty1[layout][i].x + x;
        }
        DAT_BuildingsState.buildings[buildingID].hopFarmLayoutCode = layout != 0 ? 7 : 81;
        do {
            this->getBuildingSizeIndexMappingData(index, 3);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= OpenSHC::Map::LogicHelpers::L_BUILDING;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            this->setTerrain(playerID, tile, this->buildingY + y, 2, OpenSHC::Map::LogicHelpers::L_NONE,
                OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
            index++;
        } while (index < this->constructionTileCount);
        for (int i = 0; i < countof(DAT_TerrainDefinedData.HopFarmProperty1[0]); i++) {
            int const tile
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData
                                             .HopFarmProperty1[DAT_GameState.playerDataArray[playerID].hopFarmVariation]
                                                              [i]
                                             .y
                          + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.HopFarmProperty1[DAT_GameState.playerDataArray[playerID].hopFarmVariation][i].x
                + x;
            this->resetTileAndClearMoat(tile);
            this->LogicLayer[tile] |= OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
            this->BuildingLayer[tile] = buildingID;
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
                DAT_TerrainDefinedData.HopFarmProperty1[DAT_GameState.playerDataArray[playerID].hopFarmVariation][i].y
                    + y,
                tile);
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        }
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_GameState.playerDataArray[playerID].hopFarmVariation += 1;
        if (DAT_GameState.playerDataArray[playerID].hopFarmVariation > 1) {
            DAT_GameState.playerDataArray[playerID].hopFarmVariation = 0;
        }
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
