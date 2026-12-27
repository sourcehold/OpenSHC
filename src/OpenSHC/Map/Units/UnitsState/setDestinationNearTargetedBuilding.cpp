#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053E0E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053DCC0
        BOOLEnum UnitsState::setDestinationNearTargetedBuilding(int unitID, int shortenedDistance)
        {
            int _areaAtUnitTile = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].targetedBuildingTile] = _areaAtUnitTile;
            DAT_PathFindingState.findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance(
                DAT_UnitsState.units[unitID].targetedBuildingTile, 1, _areaAtUnitTile,
                DAT_UnitsState.units[unitID].owner, shortenedDistance, DAT_UnitsState.units[unitID].facingDirection);
            if (DAT_PathFindingState.searchQueue.destinationsArray[0].tile1 == 0) {
                return FALSE;
            }
            if (DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper == 0) {
                return FALSE;
            }
            int _destinationY
                = DAT_ViewportRenderState
                      .tileTranslationMatrix_YComponent[DAT_PathFindingState.searchQueue.destinationsArray[0].tile1];
            int _destinationX = DAT_PathFindingState.searchQueue.destinationsArray[0].tile1
                - DAT_ViewportRenderState.translationMatrix[_destinationY].addXgetTile;
            DAT_UnitsState.units[unitID].plannedDestinationX = _destinationX;
            DAT_UnitsState.units[unitID].targetingType = OpenSHC::Map::Units::UIT_NONE;
            DAT_PathFindingState.forceLinkagePathfinding = 1;
            DAT_UnitsState.units[unitID].plannedDestinationY = _destinationY;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.setDestinationForUnit(unitID, _destinationX, _destinationY, 0);
            if (DAT_UnitsState.units[unitID].isLargeUnit != 0) {
                DAT_UnitsState.changeDestinationByAmount(unitID, 2);
            }
            DAT_UnitsState.units[unitID].attackAtTileY
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                      [DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper];
            DAT_UnitsState.units[unitID].targetedBuildingTile
                = DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper;
            DAT_UnitsState.units[unitID].attackAtTileX
                = DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper
                - DAT_ViewportRenderState.translationMatrix[DAT_UnitsState.units[unitID].attackAtTileY].addXgetTile;
            return TRUE;
        }

    }
}
}
