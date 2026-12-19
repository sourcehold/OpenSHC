#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00506AD0
    void TileMapState::updatePathLinkagesForBuilding(int buildingID)
    {
        int buildingSizeTileIndex = 0;

        do {
            this->getBuildingSizeIndexMappingData(
                buildingSizeTileIndex, DAT_BuildingsState.buildings[buildingID].widthOrHeight);
            int tileUnk = DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].y + this->buildingY]
                              .addXgetTile
                + DAT_BuildingsState.buildings[buildingID].x + this->buildingX;
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
                DAT_BuildingsState.buildings[buildingID].y + this->buildingY, tileUnk);
            this->clearMoat(tileUnk);
            buildingSizeTileIndex++;
        } while (buildingSizeTileIndex < this->constructionTileCount);

        short buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
        if (buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_WOODGATE1) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToGates(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_STONEKEEP) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_STRONGHOLD) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_KEEPFOUR) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_KEEPFIVE) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToKeeps(buildingID);
            return;
        }
        if (buildingType == OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED) {
            DAT_PathFindingState.updatePathLinkageTileMapRelatedToSiegeTower(buildingID);
        }
    }

}
}
