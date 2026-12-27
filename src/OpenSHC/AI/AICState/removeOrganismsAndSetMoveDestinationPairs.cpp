#include "../AICState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE680
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE430
    void AICState::removeOrganismsAndSetMoveDestinationPairs(int playerID)
    {
        // Clear a tree standing on the target tile
        int const organismID
            = DAT_TileMapState
                  .OrganismLayer[DAT_ViewportRenderState
                                     .translationMatrix[DAT_GameState.playerDataArray[playerID].shortestDistanceY]
                                     .addXgetTile
                      + DAT_GameState.playerDataArray[playerID].shortestDistanceX];
        if (organismID != 0) {
            DAT_LandscapeState.removeTree(organismID);
        }

        // Hardcoded exception: the Sultan keeps a smaller distance than all other AIs
        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        int extraDistance;
        if (aicIndex == OpenSHC::AI::AIT_SULTAN - 1) {
            extraDistance = AAED_SULTAN;
        } else {
            extraDistance = AAED_OTHER;
        }
        DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(DAT_GameState.playerDataArray[playerID].shortestDistanceX,
            DAT_GameState.playerDataArray[playerID].shortestDistanceY, -1, -1, 10000, FALSE);
        DAT_PathFindingState.setMoveDestinationPairs(playerID - 1,
            DAT_GameState.playerDataArray[playerID].attackedPlayerID,
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].minHackPathCost + extraDistance);
    }

}
}
