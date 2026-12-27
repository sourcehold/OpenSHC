#include "../Navigation.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentClimbDataID.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A53A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004A5230
    void __cdecl Navigation::UpdateClimbDataState07()
    {
        if (DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].sourceUID
            != DAT_BuildingsState.buildings[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].buildingID].uid) {
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].canBeUsed = FALSE;
        }
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].isRecognizedByPathfinding = TRUE;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topXPosition
            = DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomXPosition;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topYPosition
            = DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomYPosition - 2;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topTilePosition
            = DAT_ViewportRenderState
                  .translationMatrix[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topYPosition]
                  .addXgetTile
            + DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topXPosition;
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
