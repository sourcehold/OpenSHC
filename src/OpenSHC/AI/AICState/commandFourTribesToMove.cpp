#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFA10
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF7C0
    void AICState::commandFourTribesToMove(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;

        int destIndex = 0;
        for (int i = 0; i < 3; i++) {
            int tribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_BREACH_08_01 + i];
            if (tribeID == 0)
                continue;
            if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[i + OpenSHC::AI::Tribes::AITI_BREACH_08_01])
                continue;

            DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_STAND_GROUND;
            DAT_TribesState.giveTribeMoveInstruction(tribeID,
                DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[playerID - 1][destIndex].x,
                DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[playerID - 1][destIndex].y, 0, 0,
                OpenSHC::Map::Units::Instructions::UMSE_0);
            destIndex++;
        }
    }

}
}
