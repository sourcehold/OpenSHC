#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIType;
    using OpenSHC::AI::AITypeInt;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4CF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4940
    void AICState::updateTribeLocations(int playerID)
    {
        AITypeInt const aiType = DAT_GameState.playerDataArray[playerID].aiType;

        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }

        DAT_GameState.playerDataArray[playerID].defWallPatrolRallyTimeWaitCounter++;

        if (DAT_GameState.playerDataArray[playerID].defWallPatrolRallyTimeWaitCounter
            >= this->aics[aiType - 1].defWallPatrolRallyTime) {

            DAT_GameState.playerDataArray[playerID].defWallPatrolRallyTimeHits++;

            DAT_GameState.playerDataArray[playerID].defWallPatrolRallyTimeWaitCounter = 0;
        }

        this->ifHasTribe0SendUnitsToKeep(playerID);

        this->sendTribeAtOffset1ToCampfire(playerID);

        if (DAT_GameState.mapAndTime.monthTicks == playerID) {

            this->digNearestMoat(playerID);
        }

        this->sendRangedUnitTribesToAIVSlotsOrKeepIfNervous(playerID);

        this->sendCertainUnitTribesToAIVSlotsOrKeepIfNervousAndNotEnclosed(playerID);

        this->sendWallPatrolUnitTribesToAIVLocations(playerID);

        this->sendOilMenForOilPickupOrToAIVLocations(playerID);

        this->aiGiveOuterPatrolCommand(playerID);
    }

}
}
