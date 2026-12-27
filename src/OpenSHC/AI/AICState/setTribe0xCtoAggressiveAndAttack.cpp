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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF650
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF400
    void AICState::setTribe0xCtoAggressiveAndAttack(int playerID)
    {
        int tribeIndex = OpenSHC::AI::Tribes::AITI_BREACH_BASIC_02_01;
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL) {
            return;
        }

        int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex];
        if (tribeID == 0) {
            return;
        }
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex]) {
            return;
        }
        if (DAT_TribesState.tribes[tribeID].selectionTargetUnitID == 0) {
            return;
        }

        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
        DAT_TribesState.assignAttackTargetsForTribe(tribeID, Map::Units::STBT_0x3f2);
    }
}
}
