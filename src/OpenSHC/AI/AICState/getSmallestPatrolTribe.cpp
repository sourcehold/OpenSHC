#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCD40
    // FUNCTION: STRONGHOLDCRUSADER 0x004CCAF0
    int AICState::getSmallestPatrolTribe(int playerID, int tribeCount)
    {
        int i = 0;
        int selectedTribeID = 0;
        int selectedIndex = 0;
        int lowestSize = 1000;

        for (;; i++) {
            if (i >= tribeCount) {
                if (selectedTribeID == 0)
                    return 0;
                break;
            }

            int const tribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_PATROL_FIRST + i];
            if (tribeID == 0
                || DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID]
                        .aiTribeUIDs[i + OpenSHC::AI::Tribes::AITI_PATROL_FIRST]) {
                selectedTribeID = DAT_TribesState.createTribeForPlayer(playerID);
                selectedIndex = i;
                break;
            }

            if (DAT_TribesState.tribes[tribeID].size < lowestSize) {
                lowestSize = DAT_TribesState.tribes[tribeID].size;
                selectedTribeID = tribeID;
                selectedIndex = i;
            }
        }

        DAT_GameState.playerDataArray[playerID].aiTribeIDs[selectedIndex + OpenSHC::AI::Tribes::AITI_PATROL_FIRST]
            = selectedTribeID;
        DAT_GameState.playerDataArray[playerID].aiTribeUIDs[selectedIndex + OpenSHC::AI::Tribes::AITI_PATROL_FIRST]
            = DAT_TribesState.tribes[selectedTribeID].uid;
        return selectedTribeID;
    }
}
}
