#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CEDA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CEB50
    void AICState::giveMoveCommandToAttackTribes(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;

        int destIndex = 0;
        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxAttackTribes1); i++) {
            int tribeType = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01
                || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_10_01
                || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_05_01)
                continue;

            for (int j = 0; j < tribeCount; j++) {
                int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                DAT_TribesState.tribes[tribeID].unitStance = (char)(SEC_RNG.currentNumber2 & 1);
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[playerID - 1][destIndex].x,
                    DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[playerID - 1][destIndex].y, 0, 0,
                    OpenSHC::Map::Units::Instructions::UMSE_0);
                destIndex++;
            }
        }
    }

}
}
