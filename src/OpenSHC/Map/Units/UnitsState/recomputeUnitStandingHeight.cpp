#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F4F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F0D0
        void UnitsState::recomputeUnitStandingHeight(int unitID)
        {
            int _tile = this->units[unitID].tile;
            uint _logicFlags = DAT_TileMapState.LogicLayer[_tile]
                & (LogicHelpers::L_STAIRS | LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_BUILDING
                    | LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_LOW_WALL);
            int _buildingID = DAT_TileMapState.BuildingLayer[_tile];
            this->units[unitID].buildingHeight = 0;
            this->units[unitID].offsetGraphicsHeight = 0;
            if (_logicFlags != 0) {
                if ((_logicFlags & LogicHelpers::L_STAIRS) != 0) {
                    this->units[unitID].buildingHeight = STHT_STAIRS;
                } else if ((_logicFlags & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                    if (_buildingID != 0) {
                        if (this->units[unitID].gatePassageCountdown != 0) {
                            this->units[unitID].buildingHeight = -STHT_GATEHOUSE_PASSAGE_DEPTH;
                            if (this->units[unitID].terrainOrClimbHeight - STHT_GATEHOUSE_PASSAGE_DEPTH
                                < STHT_GATEHOUSE_PASSAGE_MIN_HEIGHT) {
                                this->units[unitID].buildingHeight = 0;
                            }
                            this->units[unitID].wasOnStoneGate = 1;
                        } else {
                            this->units[unitID].buildingHeight = STHT_GATEHOUSE_TOP;
                        }
                    } else {
                        this->units[unitID].buildingHeight = STHT_WALL;
                    }
                } else if ((_logicFlags & LogicHelpers::L_BUILDING) != 0) {
                    this->units[unitID].buildingHeight = STHT_BUILDING;
                } else if ((_logicFlags & LogicHelpers::L_KEEP_NON_MANOR_HOUSE) != 0) {
                    if (this->units[unitID].gatePassageCountdown == 0
                        && this->units[unitID].unitType != OpenSHC::Map::Units::UT_S_TOWER) {
                        this->units[unitID].buildingHeight
                            = DAT_BuildingsState.getBuildingHeightForBuildingID(_buildingID);
                    }
                    this->units[unitID].offsetGraphicsHeight
                        = DAT_BuildingsState.getOffsetGraphicsHeightForBuildingID(_buildingID);
                    this->units[unitID].terrainOrClimbHeight = DAT_BuildingsState.buildings[_buildingID].terrainHeight;
                }
            } else if (_buildingID != 0) {
                if (DAT_BuildingsState.buildings[_buildingID].buildingType == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
                    this->units[unitID].buildingHeight = STHT_DRAWBRIDGE - this->units[unitID].terrainOrClimbHeight;
                }
            } else if (this->units[unitID].wasOnStoneGate != 0) {
                this->units[unitID].terrainOrClimbHeight = DAT_TileMapState.HeightLayer[_tile];
                this->units[unitID].wasOnStoneGate = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress != 0) {
                this->units[unitID].buildingHeight += DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress;
            }
        }

    }
}
}
