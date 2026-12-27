#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D2B90
    // FUNCTION: STRONGHOLDCRUSADER 0x004D27E0
    void AICState::addUnitToItsTribe(int unitID, int aiUnitBehaviourType)
    {
        int owner = DAT_UnitsState.units[unitID].owner;
        if (DAT_GameState.playerDataArray[owner].aiType == AITA_NULL)
            return;

        DAT_UnitsState.units[unitID].aiUnitBehaviourType = aiUnitBehaviourType;
        int tribeID = this->addUnitToSmallestBehaviourTypeTribe(owner, unitID, aiUnitBehaviourType);
        if (tribeID != 0)
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
    }
}
}
