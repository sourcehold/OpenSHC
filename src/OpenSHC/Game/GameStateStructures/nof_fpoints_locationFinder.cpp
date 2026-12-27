#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456AA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00456870
    void GameStateStructures::nof_fpoints_locationFinder()
    {
        if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
            return;
        }
        DAT_PathFindingState.findLinkageBasedPathThroughFreeTiles(DAT_TroopValueState.attackInfo.nof_fpointsArray[0][0],
            DAT_TroopValueState.attackInfo.nof_fpointsArray[0][1], -1, -1, 1000000, 0);
        DAT_PathFindingState.searchCertainPathLayer();
    }

}
}
