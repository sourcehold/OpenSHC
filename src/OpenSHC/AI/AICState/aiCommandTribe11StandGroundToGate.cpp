#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF6C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF470
    void AICState::aiCommandTribe11StandGroundToGate(int playerID)
    {
        int tribeIndex = OpenSHC::AI::Tribes::AITI_BREACH_BASIC_01_01;
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL)
            return;
        int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex];
        if (tribeID == 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex])
            return;
        if (DAT_TribesState.tribes[tribeID].selectionTargetUnitID == 0)
            return;

        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_STAND_GROUND;
        if (DAT_TroopValueState.moveTribeToNearbyGatehouse(tribeID) == 0)
            DAT_TroopValueState.moveTowardsParticularUnits(tribeID);
    }
}
}
