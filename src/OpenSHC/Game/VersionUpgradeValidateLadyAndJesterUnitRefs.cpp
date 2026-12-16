#include "../Game.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x0045ACC0
void Game::VersionUpgradeValidateLadyAndJesterUnitRefs()
{
    for (int playerID = 1; playerID < 9; ++playerID) {
        int ladyID = DAT_GameState.playerDataArray[playerID].ladyIDUnk;
        if (ladyID != 0
            && DAT_GameState.playerDataArray[playerID].someUnitIDSelfRef != DAT_UnitsState.units[ladyID].uid) {
            DAT_GameState.playerDataArray[playerID].ladyIDUnk = 0;
            DAT_GameState.playerDataArray[playerID].someUnitIDSelfRef = 0;
        }
        int jesterID = DAT_GameState.playerDataArray[playerID].jesterIDUnk;
        if (jesterID != 0
            && DAT_GameState.playerDataArray[playerID].someUnitIDSelfRef_2 != DAT_UnitsState.units[jesterID].uid) {
            DAT_GameState.playerDataArray[playerID].jesterIDUnk = 0;
            DAT_GameState.playerDataArray[playerID].someUnitIDSelfRef_2 = 0;
        }
    }
}

}
