#include "../Buildings.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418B30
    // FUNCTION: STRONGHOLDCRUSADER 0x00418B20
    void Buildings::UpdateKeepDoor()
    {
        int const keepID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].quarryStockpileID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].orientation
            = DAT_BuildingsState.buildings[keepID].orientation;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].useOffsetGraphics == 0;
        if (DAT_BuildingsState.buildings[keepID].buildingType == BT_MANORHOUSE) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gfxOffset = 1331;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID = 1327;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].keepSpriteVariantOffset = 0;
            if (DAT_TileMapState.mapOrientation != 0 && DAT_TileMapState.mapOrientation != 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -42;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 34;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -2;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -44;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 32;
            }
        } else if (DAT_BuildingsState.buildings[keepID].buildingType == BT_STONEKEEP
            || DAT_BuildingsState.buildings[keepID].buildingType == BT_STRONGHOLD) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gfxOffset = 1326;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID = 1322;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].keepSpriteVariantOffset = 0;
            if (DAT_TileMapState.mapOrientation != 0 && DAT_TileMapState.mapOrientation != 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -64;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = 14;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 30;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -63;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 28;
            }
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
