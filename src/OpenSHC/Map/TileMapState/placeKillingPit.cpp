#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005148A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00514520
    void TileMapState::placeKillingPit(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int variation, int averageHeight)
    {
        /* the original masks the terrain bits once, before the building is even created */
        int grassOrScrub = this->Logic2Layer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x]
            & (OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS | OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        this->placedBuildingID = buildingID;
        if (buildingType != OpenSHC::Map::Buildings::BT_KILLINGPIT) {
            averageHeight -= 4;
            if (averageHeight < 0) {
                averageHeight = 0;
            }
        }

        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (index < countof(DAT_BuildingsState.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = (uchar)buildingType;
            if (buildingType != OpenSHC::Map::Buildings::BT_KILLINGPIT) {
                /* bug:fixme: a pit dug in grass comes back as thick scrub, not as the terrain it replaced */
                if (grassOrScrub != 0) {
                    this->setTerrain(playerID, tile, this->buildingY + y, 3, OpenSHC::Map::LogicHelpers::L_NONE,
                        OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB);
                } else {
                    this->setTerrain(playerID, tile, this->buildingY + y, 3, OpenSHC::Map::LogicHelpers::L_NONE,
                        OpenSHC::Map::LogicHelpers::L2_EARTH_AND_STONES);
                }
            }
            index++;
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
