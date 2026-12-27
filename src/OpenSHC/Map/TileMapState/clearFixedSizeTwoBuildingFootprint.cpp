#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_INNER;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB1D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAE50
    void TileMapState::clearFixedSizeTwoBuildingFootprint(int x, int y)
    {
        int buildingSizeTileIndex = 0;

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, 2);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->LogicLayer[tile] &= ~(L_STOCKPILE | L_WALL_OR_GATEHOUSE | L_CRENEL | L_BUILDING | L_STAIRS
                | L_CRENEL_MERLON | L_KEEP_NON_MANOR_HOUSE);
            int buildingID = this->BuildingLayer[tile];
            this->BuildingLayer[tile] = 0;
            if (DAT_BuildingsState.buildings[buildingID].noRubble == 0) {
                this->BuildingWasLayer[tile] = 0;
            } else {
                this->MiscDisplayLayer[tile] |= MD_RUBBLE_INNER;
            }
            buildingSizeTileIndex++;
            this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
