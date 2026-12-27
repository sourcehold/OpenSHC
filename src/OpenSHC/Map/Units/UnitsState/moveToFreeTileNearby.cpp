#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054CA30
        // FUNCTION: STRONGHOLDCRUSADER 0x0054C610
        BOOLEnum UnitsState::moveToFreeTileNearby(int unitID)
        {
            if ((DAT_TileMapState.LogicLayer[this->units[unitID].tile]
                    & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                != 0) {
                if (DAT_PathFindingState.findDirectNeighbourWalkableTile(
                        this->units[unitID].x, this->units[unitID].y)) {
                    this->setPositionOfUnit(unitID, DAT_PathFindingState.ALG_ResultX, DAT_PathFindingState.ALG_ResultY,
                        DAT_TileMapState.HeightLayer[DAT_PathFindingState.ALG_ResultTile]);
                }
                return FALSE;
            }
            if (DAT_TileMapState.UnitLayer[this->units[unitID].tile] == unitID) {
                return FALSE;
            }
            if ((DAT_TileMapState.LogicLayer[this->units[unitID].tile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                DAT_PathFindingState.findFreeTileOnDefensiveStructure(-1, this->units[unitID].x, this->units[unitID].y);
            } else {
                /* not a wall tower or gatehouse */
                DAT_PathFindingState.findPathableTileWithoutUnitWithBuildingAtXY(
                    -1, this->units[unitID].x, this->units[unitID].y);
            }
            if (DAT_PathFindingState.ALG_ResultTile == 0) {
                return FALSE;
            }
            if (!DAT_UnitsState.setDestinationForUnit(
                    unitID, DAT_PathFindingState.ALG_ResultX, DAT_PathFindingState.ALG_ResultY, 0)) {
                return FALSE;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            return TRUE;
        }

    }
}
}
