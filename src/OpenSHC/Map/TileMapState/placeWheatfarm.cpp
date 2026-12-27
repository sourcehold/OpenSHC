#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;
    using OpenSHC::Map::LogicHelpers::L_NONE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005152B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00514F30
    void TileMapState::placeWheatfarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, 3, playerID, variation);
        this->placedBuildingID = buildingID;
        this->markBuildingFootprintFlag(x, y, 9);

        for (int i = 0; i < countof(DAT_TerrainDefinedData.WheatFarmTiles[0]); i++) {
            DAT_BuildingsState.buildings[buildingID].tileRefs[i]
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData
                                             .WheatFarmTiles[DAT_GameState.playerDataArray[playerID].wheatFarmVariation]
                                                            [i]
                                             .y
                          + y]
                      .addXgetTile
                + x
                + DAT_TerrainDefinedData.WheatFarmTiles[DAT_GameState.playerDataArray[playerID].wheatFarmVariation][i]
                      .x;
        }
        DAT_GameState.playerDataArray[playerID].wheatFarmVariation++;
        if (DAT_GameState.playerDataArray[playerID].wheatFarmVariation > 1) {
            DAT_GameState.playerDataArray[playerID].wheatFarmVariation = 0;
        }

        do {
            this->getBuildingSizeIndexMappingData(index, 3);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            this->setTerrain(playerID, tile, this->buildingY + y, 2, L_NONE, L2_THICK_SCRUB);
            index++;
        } while (index < this->constructionTileCount);

        for (int i = 0; i < countof(DAT_TerrainDefinedData.WheatFarmTiles[0]); i++) {
            int tile = DAT_BuildingsState.buildings[buildingID].tileRefs[i];
            this->resetTileAndClearMoat(tile);
            this->LogicLayer[tile] |= L_FARM_FIELD_WHEAT;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        }
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);

        Game::Player::PlayerData const& player = DAT_GameState.playerDataArray[playerID];
        if (playerID == DAT_GameSynchronyState.currentPlayerSlotID
            && DAT_BuildingsState.buildings[buildingID].buildingTypeBasedEmployeeCount > player.availablePeasantsAtFire
            && (player.populationCap <= player.currentPopulation || player.popularity < PSWN_MIN_POPULARITY)) {
            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                1, OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, 1, 0, 100, 6000);
        }
    }

}
}
