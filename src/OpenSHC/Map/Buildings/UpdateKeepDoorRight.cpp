#include "../Buildings.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00418A60
    void Buildings::UpdateKeepDoorRight()
    {
        DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].renderAnimation = 0;
        int const keepID = DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].quarryStockpileID;
        DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].orientation
            = DAT_BuildingsState::instance.buildings[keepID].orientation;
        if (DAT_BuildingsState::instance.buildings[keepID].buildingType == BT_MANORHOUSE) {
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].gfxOffset = 1329;
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].spriteID = 1320;
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].unknownManorHouseOrStoneKeepRelated
                = 0;
        } else if (DAT_BuildingsState::instance.buildings[keepID].buildingType == BT_STONEKEEP
            || DAT_BuildingsState::instance.buildings[keepID].buildingType == BT_STRONGHOLD) {
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].gfxOffset = 1324;
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].spriteID = 1318;
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].unknownManorHouseOrStoneKeepRelated
                = 0;
        }
        if (DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].spriteID
            != DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].oldVisualActiveState) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::updateBuildingGraphicsLayer, DAT_TileMapState::ptr)(
                DAT_CurrentBuildingID::instance);
            DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].oldVisualActiveState
                = DAT_BuildingsState::instance.buildings[DAT_CurrentBuildingID::instance].spriteID;
        }
    }

}
}
