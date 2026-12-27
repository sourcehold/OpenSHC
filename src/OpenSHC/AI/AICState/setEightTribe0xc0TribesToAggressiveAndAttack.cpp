#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF830
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF5E0
    void AICState::setEightTribe0xc0TribesToAggressiveAndAttack(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL) {
            return;
        }

        for (int i = 0; i < 8; i++) {
            int const tribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[i + OpenSHC::AI::Tribes::AITI_BREACH_11_01];
            if (tribeID == 0) {
                continue;
            }
            if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[i + OpenSHC::AI::Tribes::AITI_BREACH_11_01]) {
                continue;
            }
            if (DAT_TribesState.tribes[tribeID].selectionTargetUnitID == 0) {
                continue;
            }
            DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
            DAT_TribesState.assignAttackTargetsForTribe(tribeID, Map::Units::STBT_0x3f2);
        }
    }
}
}
