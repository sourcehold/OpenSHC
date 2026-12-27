#include "../AICState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE600
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE3B0
    void AICState::setNextMoveLocationForUnits(int playerID)
    {
        int const organismID
            = DAT_TileMapState
                  .OrganismLayer[DAT_ViewportRenderState
                                     .translationMatrix[DAT_GameState.playerDataArray[playerID].shortestDistanceY]
                                     .addXgetTile
                      + DAT_GameState.playerDataArray[playerID].shortestDistanceX];
        if (organismID != 0) {
            DAT_LandscapeState.removeTree(organismID);
        }

        DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(DAT_GameState.playerDataArray[playerID].shortestDistanceX,
            DAT_GameState.playerDataArray[playerID].shortestDistanceY, -1, -1, 4000, FALSE);
        DAT_PathFindingState.setDestinationPairsBasedOnPreviousSearch(
            playerID - 1, DAT_GameState.playerDataArray[playerID].attackedPlayerID);
    }

}
}
