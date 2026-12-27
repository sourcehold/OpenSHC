#include "../Map.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501570
// FUNCTION: STRONGHOLDCRUSADER 0x005011F0
void Map::UpgradeMapLogicClearStaleRaisedGatehouseFlags()
{
    for (int tile = 0; tile < OpenSHC::Map::MC_MAP_TILES_COUNT; ++tile) {
        if ((DAT_TileMapState.MiscDisplayLayer[tile] & LogicHelpers::MD_GATEHOUSE_RAISED) != 0) {
            short buildingID = DAT_TileMapState.BuildingLayer[tile];
            int type;
            if (buildingID == 0
                || (type = DAT_BuildingsState.buildings[buildingID].buildingType) < Buildings::BT_GATEHOUSELARGE
                || type > Buildings::BT_WOODGATE1) {
                DAT_TileMapState.MiscDisplayLayer[tile] &= ~LogicHelpers::MD_GATEHOUSE_RAISED;
            }
        }
    }
}

}
