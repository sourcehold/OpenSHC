#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BT_MANORHOUSE;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FAAE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FA760
    void TileMapState::demolishBuildingsInKeepsConstructionFootprint(
        int playerID, int x, int y, BuildingTypeShort buildingType, int size, int orientation, int height)
    {
        int index = 0;
        int const keepX = x;
        int const keepY = y;
        do {
            this->getBuildingSizeIndexMappingData(index, size);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
            index++;
        } while (index < this->constructionTileCount);

        // The keep index is written out at every use: a local for it, or reusing the parameter, turns the
        // original's lea into a sub.
        {
            int const tile
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][0].y
                          + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][0].x + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
        }

        {
            int const tile
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][1].y
                          + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][1].x + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
        }

        {
            int const tile
                = DAT_ViewportRenderState
                      .translationMatrix[DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][2].y
                          + y]
                      .addXgetTile
                + DAT_TerrainDefinedData.keepDoorOffsets[buildingType - BT_MANORHOUSE][0][2].x + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
        }

        x += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[buildingType - BT_MANORHOUSE][0].xOffset;
        y += DAT_TerrainDefinedData.keepOutbuildingOffsets_0x384[buildingType - BT_MANORHOUSE][0].yOffset;
        index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, 7);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
            index++;
        } while (index < this->constructionTileCount);

        x = keepX + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[buildingType - BT_MANORHOUSE][0].xOffset;
        y = keepY + DAT_TerrainDefinedData.keepOutbuildingOffsets_0x3e4[buildingType - BT_MANORHOUSE][0].yOffset;
        index = 0;
        do {
            this->getBuildingSizeIndexMappingData(index, 5);
            int const tile
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (this->BuildingLayer[tile] != 0) {
                this->showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(this->BuildingLayer[tile]);
            }
            index++;
        } while (index < this->constructionTileCount);

        for (int buildingID = 1; buildingID < countof(DAT_BuildingsState.buildings); buildingID++) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_REMOVE) {
                DAT_BuildingsState.deleteBuilding(buildingID);
            }
        }
    }

}
}
