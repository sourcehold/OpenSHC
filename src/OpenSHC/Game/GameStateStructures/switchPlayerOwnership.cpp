#include "../GameStateStructures.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B690
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B460
    void GameStateStructures::switchPlayerOwnership(int playerID)
    {
        for (int fromPlayerID = 1; fromPlayerID < 9; ++fromPlayerID) {
            if (fromPlayerID != playerID) {
                this->changePlayerOwnership(fromPlayerID, playerID);
            }
        }
        DAT_AICState.recomputeAIZonerLayer();
    }

}
}
