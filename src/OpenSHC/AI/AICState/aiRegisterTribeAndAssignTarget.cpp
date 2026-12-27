#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1D00
    // FUNCTION: STRONGHOLDCRUSADER 0x004D1950
    void AICState::aiRegisterTribeAndAssignTarget(int tribeID, int tribeUID)
    {
        if (DAT_TribesState.tribes[tribeID].size > 0) {
            if (DAT_GameState.playerDataArray[DAT_TribesState.tribes[tribeID].owner].aiType == OpenSHC::AI::AIT_NULL)
                return;

            for (int i = 0; i < countof(this->tribeIDArray); i++) {
                int existingTribeID = this->tribeIDArray[i];
                if (existingTribeID != 0 && DAT_TribesState.tribes[existingTribeID].uid == this->tribeUIDArray[i])
                    continue;

                this->tribeIDArray[i] = tribeID;
                this->tribeUIDArray[i] = tribeUID;
                this->setTargetForTribeBasedOnTargetChoiceLogic(DAT_TribesState.tribes[tribeID].owner, tribeID);
                return;
            }
            return;
        }
        DAT_TribesState.tribes[tribeID].tribeState = 3;
    }

}
}
