#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D2B40
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2790
    void AICState::aiAssignUnitToRaidTribe(int unitID)
    {
        int owner = DAT_UnitsState.units[unitID].owner;
        if (DAT_GameState.playerDataArray[owner].aiType == AITA_NULL)
            return;

        DAT_UnitsState.units[unitID].aiUnitBehaviourType = OpenSHC::AI::AIUBT_RAID;
        int tribeID = this->getRaidTribeForUnit(owner, unitID);
        if (tribeID != 0)
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
    }
}
}
