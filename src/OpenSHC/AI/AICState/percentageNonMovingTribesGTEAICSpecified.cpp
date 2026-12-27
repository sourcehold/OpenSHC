#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIType;
    using OpenSHC::AI::AITypeInt;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CEFE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CED90
    BOOLEnum AICState::percentageNonMovingTribesGTEAICSpecified(int playerID)
    {
        AITypeInt const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return FALSE;
        }

        int const aicIndex = aiType - 1;
        int tribeTotal = 0;
        int notReallyMoving = 0;

        for (int i = 0; i < 11; i++) {
            int const tribeIndex = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;

            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex + j]) {
                    continue;
                }

                tribeTotal++;
                if (DAT_TribesState.tribes[tribeID].percentageMoving < ATAP_RALLIED_BELOW) {
                    notReallyMoving++;
                }
            }
        }

        if (tribeTotal <= 0) {
            return FALSE;
        }

        return notReallyMoving * 100 / tribeTotal >= this->aics[aicIndex].AttMovingTribesThreshold;
    }

}
}
