#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457120
    // FUNCTION: STRONGHOLDCRUSADER 0x00456EF0
    void GameStateStructures::addSignpostToBuildingEntryData(int buildingID)
    {
        int signpostSlot;
        for (signpostSlot = 0; signpostSlot < 8; ++signpostSlot) {
            if (this->mapAndTime.signpostIDs[signpostSlot] == 0
                || DAT_BuildingsState.buildings[this->mapAndTime.signpostIDs[signpostSlot]].buildingType
                    != Map::Buildings::BT_SIGNPOST) {
                this->mapAndTime.signpostIDs[signpostSlot] = buildingID;
                break;
            }
        }
        if (signpostSlot >= 8) {
            DAT_BuildingsState.deleteBuilding(this->mapAndTime.signpostIDs[7]);
            signpostSlot = 7;
            this->mapAndTime.signpostIDs[7] = buildingID;
        }
        DAT_BuildingsState.determineBuildingEntranceFromKeepArea(buildingID, 1, FALSE);
        this->mapAndTime.signpostEntryData[signpostSlot].x = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
        this->mapAndTime.signpostEntryData[signpostSlot].y = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
        this->mapAndTime.signpostEntryData[signpostSlot].tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
            + DAT_ViewportRenderState.translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                  .addXgetTile;
        DAT_PathFindingState.findMapBorderEdgeTileAndStoreInSignpostData(signpostSlot, Map::MC_MAP_TILES_COUNT,
            DAT_BuildingsState.buildings[buildingID].buildingEntryX,
            DAT_BuildingsState.buildings[buildingID].buildingEntryY);
    }

}
}
