#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD310
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD0C0
    void AICState::sendUnitsToKeep(int tribeID, int playerID)
    {
        int const keepID
            = DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].id;
        if (keepID <= 0) {
            return;
        }

        DAT_TribesState.commandUnitsToLocation(
            tribeID, DAT_BuildingsState.buildings[keepID].x + 3, DAT_BuildingsState.buildings[keepID].y + 4, 0);
    }
}
}
