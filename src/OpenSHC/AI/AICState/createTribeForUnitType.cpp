#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCB60
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC910
    int AICState::createTribeForUnitType(int playerID, int unitSelectionTypeIndex)
    {
        int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[unitSelectionTypeIndex];
        if (tribeID != 0
            && DAT_TribesState.tribes[tribeID].uid
                == DAT_GameState.playerDataArray[playerID].aiTribeUIDs[unitSelectionTypeIndex])
            return tribeID;

        tribeID = DAT_TribesState.createTribeForPlayer(playerID);
        DAT_GameState.playerDataArray[playerID].aiTribeIDs[unitSelectionTypeIndex] = tribeID;
        DAT_GameState.playerDataArray[playerID].aiTribeUIDs[unitSelectionTypeIndex]
            = DAT_TribesState.tribes[tribeID].uid;
        return tribeID;
    }
}
}
