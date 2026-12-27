#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC7F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC5A0
    int AICState::assignRequiredIdleEngineersToNewTribe(int playerID, int count)
    {
        int const tribeID = DAT_TribesState.createTribeForPlayer(playerID);
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (count <= 0)
                break;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].dying)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ENGINEER)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_HARASS_SIEGE)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_ENGINEERING)
                continue;
            if (DAT_UnitsState.units[unitID].isOilDutyEngineer != 0)
                continue;
            if (DAT_UnitsState.units[unitID].state.generic != Map::Units::States::US_RALLYING
                && DAT_UnitsState.units[unitID].state.engineer != Map::Units::States::USEN_IDLING_ALERT
                && DAT_UnitsState.units[unitID].state.engineer != Map::Units::States::USEN_IDLING_RELAXED)
                continue;

            if (DAT_UnitsState.units[unitID].tribeID != 0)
                DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
            count--;
        }
        return tribeID;
    }
}
}
