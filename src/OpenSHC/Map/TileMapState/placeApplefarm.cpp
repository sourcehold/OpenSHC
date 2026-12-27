#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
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
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
    using OpenSHC::Map::LogicHelpers::L_NONE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00515AC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00515740
    void TileMapState::placeApplefarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, 3, playerID, variation);
        this->placedBuildingID = buildingID;
        this->markBuildingFootprintFlag(x, y, 10);

        for (int i = 0; i < countof(DAT_TerrainDefinedData.AppleFarmOffsets); i++) {
            DAT_BuildingsState.buildings[buildingID].tileRefs[i]
                = DAT_ViewportRenderState.translationMatrix[DAT_TerrainDefinedData.AppleFarmOffsets[i].y + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.AppleFarmOffsets[i].x + x;
        }

        do {
            this->getBuildingSizeIndexMappingData(index, 3);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + x + this->buildingX;
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->setTerrain(playerID, tile, this->buildingY + y, 2, L_NONE, L2_THICK_SCRUB);
            index++;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);

        for (int i = 0; i < countof(DAT_TerrainDefinedData.AppleFarmOffsets); i++) {
            int tile = DAT_BuildingsState.buildings[buildingID].tileRefs[i];
            this->resetTileAndClearMoat(tile);
            this->LogicLayer[tile] |= L_FARM_FIELD_APPLE;
            this->ChangedLayer[tile] = 2;
            DAT_LandscapeState.placeAppleTree(buildingID, DAT_TerrainDefinedData.AppleFarmOffsets[i].x + x,
                DAT_TerrainDefinedData.AppleFarmOffsets[i].y + y);
        }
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
