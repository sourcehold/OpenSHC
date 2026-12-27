#include "../Navigation.func.hpp"

#include "OpenSHC/Map/Buildings/Enums/GatePhase.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentClimbDataID.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::GP_CLOSED;
    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A4FB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004A4E40
    void __cdecl Navigation::UpdateClimbDataGatehouseLarge()
    {
        int const buildingID = DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].buildingID;
        DAT_BuildingsState.buildings[buildingID].laddermanDataID = DAT_CurrentClimbDataID;
        if (DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].sourceUID
            != DAT_BuildingsState.buildings[buildingID].uid) {
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].canBeUsed = FALSE;
        }
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].owner = DAT_BuildingsState.buildings[buildingID].owner;
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].isRecognizedByPathfinding
            = DAT_BuildingsState.buildings[buildingID].gatePhase != GP_CLOSED;
        if (DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].ladderDirection == CD_EAST) {
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomXPosition
                = DAT_BuildingsState.buildings[buildingID].x + 7;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomYPosition
                = DAT_BuildingsState.buildings[buildingID].y + 3;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topXPosition
                = DAT_BuildingsState.buildings[buildingID].x - 1;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topYPosition
                = DAT_BuildingsState.buildings[buildingID].y + 3;
        } else if (DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].ladderDirection == CD_NORTH) {
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomXPosition
                = DAT_BuildingsState.buildings[buildingID].x + 3;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomYPosition
                = DAT_BuildingsState.buildings[buildingID].y + 7;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topXPosition
                = DAT_BuildingsState.buildings[buildingID].x + 3;
            DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].topYPosition
                = DAT_BuildingsState.buildings[buildingID].y - 1;
        }
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomTilePosition
            = DAT_ViewportRenderState
                  .translationMatrix[DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomYPosition]
                  .addXgetTile
            + DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].bottomXPosition;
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
        DAT_PathFindingState.climbData[DAT_CurrentClimbDataID].buildingArea
            = DAT_TileMapState.PathConnectionLayer
                  [DAT_ViewportRenderState.translationMatrix[DAT_BuildingsState.buildings[buildingID].y + 1].addXgetTile
                      + DAT_BuildingsState.buildings[buildingID].x + 1];
    }

}
}
