#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_MOAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00516000
    // FUNCTION: STRONGHOLDCRUSADER 0x00515C80
    void TileMapState::createWaterForDrawBridge(int buildingID)
    {
        Buildings::Building const& building = DAT_BuildingsState.buildings[buildingID];
        int const xPosition = building.x;
        int const yPosition = building.y;
        int const widthOrHeight = building.widthOrHeight;
        int buildingSizeTileIndex = 0;
        int const* drawbridgeMapping
            = DAT_TerrainDefinedData.DrawbridgeOrientationMapping[building.buildingVariation / 2];
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, 5);
            int const tile = DAT_ViewportRenderState.translationMatrix[yPosition + this->buildingY].addXgetTile
                + this->buildingX + xPosition;
            if (*drawbridgeMapping != 0) {
                this->createMoatData(DAT_BuildingsState.buildings[buildingID].owner, this->buildingX + xPosition,
                    yPosition + this->buildingY, TRUE);
                this->LogicLayer[tile] &= ~L_MOAT;
                this->setMoatVisualStateAtTile(tile, 0);
                this->HeightLayer[tile] = 0;
            }
            buildingSizeTileIndex++;
            drawbridgeMapping++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
        this->updateBuildingGraphicsLayer(buildingID);
        this->updatePathLinkagesForBuilding(buildingID);
        DAT_PathFindingState.updateWalkAndPathLayer(widthOrHeight + 6, xPosition, yPosition);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
    }

}
}
