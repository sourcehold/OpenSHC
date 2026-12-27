#include "../Buildings.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418A70
    // FUNCTION: STRONGHOLDCRUSADER 0x00418A60
    void Buildings::UpdateKeepDoorRight()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        int const keepID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].quarryStockpileID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].orientation
            = DAT_BuildingsState.buildings[keepID].orientation;
        if (DAT_BuildingsState.buildings[keepID].buildingType == BT_MANORHOUSE) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gfxOffset = 1329;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID = 1320;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].keepSpriteVariantOffset = 0;
        } else if (DAT_BuildingsState.buildings[keepID].buildingType == BT_STONEKEEP
            || DAT_BuildingsState.buildings[keepID].buildingType == BT_STRONGHOLD) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gfxOffset = 1324;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID = 1318;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].keepSpriteVariantOffset = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID;
        }
    }

}
}
