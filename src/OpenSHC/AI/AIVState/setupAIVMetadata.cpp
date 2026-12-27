#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ED280
    // FUNCTION: STRONGHOLDCRUSADER 0x004ECEF0
    int AIVState::setupAIVMetadata(int playerID)
    {
        for (int aivID = 1; aivID < 9; ++aivID) {
            if (this->aivs[aivID].playerID != 0) {
                continue;
            }

            this->aivs[aivID].playerID = playerID;

            this->aivs[aivID].aiType = DAT_GameState.playerDataArray[playerID].aiType;

            this->aivs[aivID].currentStepGoal = 0;
            this->aivs[aivID].aivPoorCounter = 0;
            this->aivs[aivID].aivSubType = 0;

            this->aivs[aivID].buildInterval = DAT_AICState.getAIBuildInterval(playerID);

            ++this->aivCount;
            return aivID;
        }
        return 0;
    }

}
}
