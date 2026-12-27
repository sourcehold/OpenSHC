#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00515DA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00515A20
    void TileMapState::clearBuildingFromTerrain(int buildingID)
    {
        uint x = DAT_BuildingsState.buildings[buildingID].x;
        uint y = DAT_BuildingsState.buildings[buildingID].y;
        uint size = DAT_BuildingsState.buildings[buildingID].widthOrHeight;
        if (DAT_BuildingsState.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_KILLINGPIT) {
            this->validateBuildingPlacementAtTile(DAT_BuildingsState.buildings[buildingID].owner, x, y);
            if (this->buildingPlacementFail != FALSE) {
                return;
            }
        }

        if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_STOCKPILE) {
            if (DAT_BuildingsState.buildings[buildingID].stockpilePartIndex == 1) {
                this->clearStockpileFootprintTiles(x, y);
            }
            this->clearFixedSizeTwoBuildingFootprint(x, y);
            this->updateAreaBasedOnSurrounding(x, y, size);
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_WHEATFARM) {
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->clearBuildingTilesAndTrees(buildingID, 36);
            this->unmarkBuildingFootprintFlag(x, y, 9);
            this->updateAreaBasedOnSurrounding(x, y, 9);
            size = 6;
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_HOPFARM) {
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->clearBuildingTilesAndTrees(buildingID, 24);
            this->unmarkBuildingFootprintFlag(x, y, 9);
            this->updateAreaBasedOnSurrounding(x, y, 9);
            size = 6;
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->clearBuildingTilesAndTrees(buildingID, 27);
            this->unmarkBuildingFootprintFlag(x, y, 10);
            this->updateAreaBasedOnSurrounding(x, y, 10);
            size = 6;
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_APPLEFARM) {
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->clearBuildingTilesAndTrees(buildingID, 8);
            this->unmarkBuildingFootprintFlag(x, y, 11);
            this->updateAreaBasedOnSurrounding(x, y, 11);
            size = 6;
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
            this->clearSizeFiveBuildingFootprintAndMoats(x, y);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->updateAreaBasedOnSurrounding(x, y, size);
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_CATAPULT
            || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_TREBUCHET
            || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_SIEGE_TOWER
            || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_BATTERING_RAM
            || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_SHIELD
            || DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_FIREBALLISTA) {
            this->clearBuildingFootprintWithEdgeRubble(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->updateAreaBasedOnSurrounding(x, y, size);
        } else if (DAT_BuildingsState.buildings[buildingID].buildingType
            == OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED) {
            this->clearBuildingFootprintAndRemoveSiegeTower(x, y, size);
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->updateAreaBasedOnSurrounding(x, y, size);
        } else {
            this->clearBuildingFootprintAndResetUnits(x, y, size);
            this->clearBuildingDisplayFlagsAndEntities(buildingID, 1);
            this->updateAreaBasedOnSurrounding(x, y, size);
        }

        if (DAT_BuildingsState.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED) {
            this->updatePathLinkagesForBuilding(buildingID);
        }
        DAT_PathFindingState.updateWalkAndPathLayer(size + 6, x, y);
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState.mapLayoutChanged = 1;
        DAT_MinimapViewState.triggerMinimapRedraw(1);
    }

}
}
