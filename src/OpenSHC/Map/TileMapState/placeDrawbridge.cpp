#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_MOAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00515160
    // FUNCTION: STRONGHOLDCRUSADER 0x00514DE0
    void TileMapState::placeDrawbridge(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
        int orientation, int averageHeight)
    {
        int index = 0;
        int buildingID = DAT_BuildingsState.setupBuildingData(
            playerID, x, y, averageHeight, (BuildingType)buildingType, buildingSize, playerID, orientation);
        int const orientationIndex = orientation / 2;
        this->placedBuildingID = buildingID;
        do {
            this->getBuildingSizeIndexMappingData(index, buildingSize);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            DAT_BuildingsState.buildings[buildingID].tileRefs[index] = tile;
            this->BuildingLayer[tile] = buildingID;
            this->BuildingWasLayer[tile] = buildingType;
            this->ChangedLayer[tile] = 2;
            if (DAT_TerrainDefinedData.DrawbridgeTileMoatProperty[index] != 0) {
                this->LogicLayer[tile] |= L_BUILDING;
            }
            if (DAT_TerrainDefinedData.DrawbridgeOrientationMapping[orientationIndex][index] != 0) {
                this->createMoatData(playerID, this->buildingX + x, this->buildingY + y, TRUE);
                this->LogicLayer[tile] &= ~L_MOAT;
                this->setMoatVisualStateAtTile(tile, 0);
                this->HeightLayer[tile] = 0;
            } else {
                this->LogicLayer[tile] &= ~L_MOAT;
            }
            index++;
        } while (index < this->constructionTileCount);
        this->setMiscDisplayLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
    }

}
}
