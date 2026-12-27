#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CEB80
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE930
    void AICState::findAttackTribePositionAndPathToDefenses(int playerID)
    {
        int x = 0;
        int y = 0;
        for (int i = 0; i < 11; i++) {
            int targetUnitID = 0;
            int const tribeType = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
                x = DAT_UnitsState.units[targetUnitID].x;
                y = DAT_UnitsState.units[targetUnitID].y;
                break;
            }
            if (targetUnitID != 0)
                break;
        }

        DAT_GameState.playerDataArray[playerID].defenseRetreatTile = 0;
        if (x == 0)
            return;

        int const tile = DAT_PathFindingState.findReachableTileNextToFriendlyDefense(playerID, x, y);
        if (tile <= 0)
            return;

        int const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
        DAT_GameState.playerDataArray[playerID].defenseRetreatTile = tile;
        DAT_GameState.playerDataArray[playerID].defenseRetreatY = tileY;
        DAT_GameState.playerDataArray[playerID].defenseRetreatX
            = tile - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
    }
}
}
