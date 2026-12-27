#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CEED0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CEC80
    BOOLEnum AICState::aiChoiceAttForceRallyPercentage(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return FALSE;
        int const aicIndex = aiType - 1;

        int activeTribes = 0;
        int rallyingTribes = 0;
        for (int i = 0; i < 11; i++) {
            int const tribeType = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                activeTribes++;
                if (DAT_TribesState.tribes[tribeID].percentageMoving < ATAP_RALLIED_BELOW)
                    rallyingTribes++;
            }
        }

        if (activeTribes <= 0)
            return FALSE;
        return rallyingTribes * 100 / activeTribes >= this->aics[aicIndex].AttForceRallyPercentage;
    }

}
}
