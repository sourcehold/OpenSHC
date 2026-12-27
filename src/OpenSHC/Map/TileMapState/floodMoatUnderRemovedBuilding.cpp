#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_MOAT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00508C90
    // FUNCTION: STRONGHOLDCRUSADER 0x00508910
    void TileMapState::floodMoatUnderRemovedBuilding(int buildingID)
    {
        int const xPosition = DAT_BuildingsState.buildings[buildingID].x;
        int const yPosition = DAT_BuildingsState.buildings[buildingID].y;
        uint const widthOrHeight = DAT_BuildingsState.buildings[buildingID].widthOrHeight;
        int const variation = DAT_BuildingsState.buildings[buildingID].buildingVariation / 2;
        int buildingSizeTileIndex = 0;
        int const* drawbridgeMapping = DAT_TerrainDefinedData.DrawbridgeOrientationMapping[variation];
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, 5);
            int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + yPosition].addXgetTile
                + this->buildingX + xPosition;
            if (*drawbridgeMapping != 0 && this->returnOwnedMoatAtTile(tile) != 0) {
                this->LogicLayer[tile] |= L_MOAT;
                this->setMoatVisualStateAtTile(tile, 2);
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
