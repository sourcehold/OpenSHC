#include "../AICState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AITypeInt;
    using OpenSHC::AI::AIUnitBehaviourType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC2C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC070
    AIUnitBehaviourType AICState::randomlySelectAttackUnitTypeToRecruit(int playerID)
    {
        AITypeInt const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return OpenSHC::AI::AIUBT_ATTUNITMAIN;
        }

        int const attackedPlayerID = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
        int const aicIndex = aiType - 1;
        int requiredCount = 0;

        // clear out flags
        for (int i = 0; i < countof(DAT_SkirmishDefinedData.attackUnitRequired); i++) {
            DAT_SkirmishDefinedData.attackUnitRequired[i].required = 0;
        }

        int engineersCount = DAT_GameState.playerDataArray[playerID].currentAttackWave * AAUN_ENGINEERS_PER_WAVE;
        if (engineersCount > this->aics[aicIndex].AttMaxEngineers) {
            engineersCount = this->aics[aicIndex].AttMaxEngineers;
        }
        if (this->aics[aicIndex].AttMaxEngineers != 0
            && DAT_GameState.playerDataArray[playerID].totalAttackingEngineerTroops < engineersCount) {
            requiredCount = 1;
            DAT_SkirmishDefinedData.attackUnitRequired[0].required = 1;
        }

        if (this->aics[aicIndex].AttDiggingUnitMax != 0
            && DAT_GameState.playerDataArray[playerID].totalDiggingUnitTroops < this->aics[aicIndex].AttDiggingUnitMax
            && DAT_GameState.playerDataArray[attackedPlayerID].moatsOwned > AAUN_MIN_TARGET_MOATS) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[1].required = 1;
        }

        if (this->aics[aicIndex].AttMaxAssassins != 0
            && DAT_GameState.playerDataArray[playerID].totalAssassinTroops < this->aics[aicIndex].AttMaxAssassins) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[2].required = 1;
        }

        if (this->aics[aicIndex].AttUnit2Max != 0
            && DAT_GameState.playerDataArray[playerID].totalUnit2Troops < this->aics[aicIndex].AttUnit2Max) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[3].required = 1;
        }

        if (this->aics[aicIndex].AttMaxLaddermen != 0
            && DAT_GameState.playerDataArray[playerID].totalLaddermenTroops < this->aics[aicIndex].AttMaxLaddermen) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[4].required = 1;
        }

        if (this->aics[aicIndex].AttMaxTunnelers != 0
            && DAT_GameState.playerDataArray[playerID].totalTunnelerTroops < this->aics[aicIndex].AttMaxTunnelers) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[5].required = 1;
        }

        if (this->aics[aicIndex].AttUnitPatrolMax != 0
            && DAT_GameState.playerDataArray[playerID].totalUnitPatrolTroops < this->aics[aicIndex].AttUnitPatrolMax) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[6].required = 1;
        }

        if (this->aics[aicIndex].AttUnitBackupMax != 0
            && DAT_GameState.playerDataArray[playerID].totalUnitBackupTroops < this->aics[aicIndex].AttUnitBackupMax) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[7].required = 1;
        }

        if (this->aics[aicIndex].AttUnitEngageMax != 0
            && DAT_GameState.playerDataArray[playerID].totalUnitEngageTroops < this->aics[aicIndex].AttUnitEngageMax) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[8].required = 1;
        }

        if (this->aics[aicIndex].AttUnitSiegeDefMax != 0
            && DAT_GameState.playerDataArray[playerID].totalUnitSiegeDefTroops
                < this->aics[aicIndex].AttUnitSiegeDefMax) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[9].required = 1;
        }

        if (this->aics[aicIndex].AttMaxDefault != 0
            && DAT_GameState.playerDataArray[playerID].totalMaxDefaultTroops < this->aics[aicIndex].AttMaxDefault) {
            requiredCount++;
            DAT_SkirmishDefinedData.attackUnitRequired[10].required = 1;
        }

        if (requiredCount <= 0) {
            return OpenSHC::AI::AIUBT_ATTUNITMAIN;
        }

        int selection = SEC_RNG.currentNumber2 % requiredCount;
        SEC_RNG.nextRandomNumber2();

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.attackUnitRequired); i++) {
            if (DAT_SkirmishDefinedData.attackUnitRequired[i].required == 0) {
                continue;
            }
            if (selection == 0) {
                return (AIUnitBehaviourType)DAT_SkirmishDefinedData.attackUnitRequired[i].unitBehaviourType;
            }
            selection--;
        }

        return OpenSHC::AI::AIUBT_ATTUNITMAIN;
    }

}
}
