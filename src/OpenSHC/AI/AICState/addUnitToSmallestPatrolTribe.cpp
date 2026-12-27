#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D2AE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2730
    void AICState::addUnitToSmallestPatrolTribe(int unitID)
    {
        int const owner = DAT_UnitsState.units[unitID].owner;
        if (DAT_GameState.playerDataArray[owner].aiType == AITA_NULL)
            return;
        int const aicIndex = DAT_GameState.playerDataArray[owner].aiType - 1;

        DAT_UnitsState.units[unitID].aiUnitBehaviourType = 4;
        int const tribeID = this->getSmallestPatrolTribe(owner, this->aics[aicIndex].OuterPatrolGroupsCount);
        DAT_TribesState.addUnitToTribe(unitID, tribeID);
    }
}
}
