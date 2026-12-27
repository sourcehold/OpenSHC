#include "../Navigation.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_CurrentClimbDataID.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A4ED0
    // FUNCTION: STRONGHOLDCRUSADER 0x004A4D60
    void __cdecl Navigation::UpdateClimbDataLadder()
    {
        int const unitID = DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].unitID;
        bool const ladderStillHeld
            = DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].sourceUID == DAT_UnitsState.units[unitID].uid
            && DAT_UnitsState.units[unitID].state.ladderman == OpenSHC::Map::Units::States::USLD_HOLDING_LADDER
            && !DAT_UnitsState.units[unitID].dying;
        if (!ladderStillHeld) {
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].canBeUsed = FALSE;
            return;
        }
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].isRecognizedByPathfinding = TRUE;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].ladderDirection
            = DAT_UnitsState.units[unitID].facingDirection;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topXPosition
            = DAT_TerrainDefinedData
                  .clockwiseCardinalTranslationMatrix[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID]
                          .ladderDirection]
                  .int_.xOffset
            + DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomXPosition;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topYPosition
            = DAT_TerrainDefinedData
                  .clockwiseCardinalTranslationMatrix[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID]
                          .ladderDirection]
                  .int_.yOffset
            + DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomYPosition;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topTilePosition
            = DAT_TileMapState.directionTranslationMatrix[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID]
                      .bottomYPosition][DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].ladderDirection]
            + DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomTilePosition;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].area
            = DAT_TileMapState
                  .PathConnectionLayer[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomTilePosition];
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].wallGroupAreaID
            = DAT_TileMapState
                  .PathConnectionLayer[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topTilePosition];
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].buildingArea = -1;
    }

}
}
