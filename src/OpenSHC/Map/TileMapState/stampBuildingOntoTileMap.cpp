#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005073E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00507060
    void TileMapState::stampBuildingOntoTileMap(int playerID, uint x, uint y, BuildingTypeShort buildingType,
        short variation, uint buildingSize, int orientation, int averageHeight)
    {
        int index = 0;
        int const buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, variation);
        this->placedBuildingID = buildingID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (index < countof(DAT_BuildingsState.buildings[buildingID].tileRefs)) {
                DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            }
            this->HeightLayer[tile] = averageHeight;
            this->LogicLayer[tile] |= L_BUILDING;
            this->BuildingLayer[tile] = buildingID;
            index++;
            this->ChangedLayer[tile] = 2;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
    }

}
}
