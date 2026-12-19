#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // Pending start gold (startResources[15]) moves into currentResources[15] every 4th tick in chunks of
    // 1 / 10 / 100 (signed compares against 0, 100 and 1000).
    // FUNCTION: STRONGHOLDCRUSADER 0x00417AA0
    void Buildings::UpdateKeepStronghold()
    {
        int owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentHealth
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].maxHealth;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 27;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointX
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + 5;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointY
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y + 4;
        if (((byte)DAT_GameCore.mapTimeInTicks & 3) == 0 && DAT_GameCore.gameMode_2 != Game::GM_EDITOR
            && DAT_GameCore.gameMode_2 != Game::GM_SIEGE_THAT) {
            int pending = DAT_GameState.playerDataArray[owner].startResources[15];
            if (pending > 0) {
                int chunk = 1;
                if (pending > 1000) {
                    chunk = 100;
                } else if (pending > 100) {
                    chunk = 10;
                }
                DAT_GameState.playerDataArray[owner].startResources[15] = pending - chunk;
                DAT_GameState.playerDataArray[owner].currentResources[15] += chunk;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                DAT_GameState.playerDataArray[owner].beforeLastMonthsGold
                    = (short)DAT_GameState.playerDataArray[owner].currentResources[15];
                DAT_GameState.playerDataArray[owner].lastMonthsGold
                    = (short)DAT_GameState.playerDataArray[owner].currentResources[15];
                DAT_GameCore.countdown = 1;
            }
        }
    }

}
}
