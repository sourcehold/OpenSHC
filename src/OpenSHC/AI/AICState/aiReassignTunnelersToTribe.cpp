#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4460
    // FUNCTION: STRONGHOLDCRUSADER 0x004D40B0
    void AICState::aiReassignTunnelersToTribe(int playerID)
    {
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].dying != 0)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_TUNNELER)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_TUNNELING)
                continue;

            if (DAT_UnitsState.units[unitID].tribeID != 0)
                DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            this->addUnitToItsTribe(unitID, 15);
        }
    }
}
}
