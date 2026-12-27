#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005070C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00506D40
    void TileMapState::placeSiegetowerPlaced(int playerID, uint x, uint y, BuildingTypeShort buildingType,
        uint buildingSize, int variation, int averageHeight)
    {
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        this->placedBuildingID = buildingID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (index < countof(DAT_BuildingsState.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_KEEP_NON_MANOR_HOUSE;
            this->BuildingLayer[tile] = buildingID;
            index++;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
    }

}
}
