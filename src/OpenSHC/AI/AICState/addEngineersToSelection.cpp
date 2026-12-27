#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC8D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC680
    int AICState::addEngineersToSelection(int playerID, int unitCount)
    {
        int const tribeID = DAT_TribesState.createTribeForPlayer(playerID);
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (unitCount <= 0)
                break;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].dying != 0)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ENGINEER)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING)
                continue;
            if (DAT_UnitsState.units[unitID].tribeID != 0)
                continue;
            if (DAT_UnitsState.units[unitID].state.engineer == Map::Units::States::USEN_WALKING_TO_SIEGE_TENT)
                continue;

            DAT_TribesState.addUnitToTribe(unitID, tribeID);
            unitCount--;
        }
        return tribeID;
    }

}
}
