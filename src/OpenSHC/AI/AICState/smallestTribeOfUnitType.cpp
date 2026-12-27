#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCBE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC990
    int AICState::smallestTribeOfUnitType(int playerID, AIVUnitType unitType)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL) {
            return 0;
        }

        int smallestTribeID = 0;
        int i = 0;
        int aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        int smallestIndex = 0;
        int count = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount[unitType];
        int smallestSize = 1000;
        // the wall patrol units are limited to the AIC's number of patrol groups
        if (count > this->aics[aicIndex].defWallPatrolGroups) {
            if (unitType == AIVUT_SPEARMAN) {
                count = this->aics[aicIndex].defWallPatrolGroups;
            } else if (unitType == AIVUT_MACEMAN) {
                count = this->aics[aicIndex].defWallPatrolGroups;
            } else if (unitType == AIVUT_HORSE_ARCHER) {
                count = this->aics[aicIndex].defWallPatrolGroups;
            }
        }

        int offset = DAT_SkirmishDefinedData.AITribeIDOffsetForAIVUnitType[unitType];
        // the count test sits inside the loop on purpose: `i < count` in the for with the empty-result test after
        // the loop compiles four instructions longer
        for (;; i++) {
            if (i >= count) {
                if (smallestTribeID == 0) {
                    return 0;
                }
                break;
            }

            // a missing tribe is created and taken at once
            int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[offset + i];
            if (tribeID == 0
                || DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[offset + i]) {
                smallestTribeID = DAT_TribesState.createTribeForPlayer(playerID);
                smallestIndex = i;
                break;
            }
            if (DAT_TribesState.tribes[tribeID].size < smallestSize) {
                smallestSize = DAT_TribesState.tribes[tribeID].size;
                smallestTribeID = tribeID;
                smallestIndex = i;
            }
        }

        DAT_GameState.playerDataArray[playerID].aiTribeIDs[offset + smallestIndex] = smallestTribeID;
        DAT_GameState.playerDataArray[playerID].aiTribeUIDs[offset + smallestIndex]
            = DAT_TribesState.tribes[smallestTribeID].uid;
        return smallestTribeID;
    }
}
}
