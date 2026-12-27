#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D43F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4040
    void AICState::addEngineersToTribe(int playerID)
    {
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].dying)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ENGINEER)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING)
                continue;
            if (DAT_UnitsState.units[unitID].tribeID != 0)
                continue;

            this->addUnitToItsTribe(unitID, 10);
        }
    }

}
}
