#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CCA00
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC7B0
    void AICState::syncBehaviourType7UnitTribes(int playerID)
    {
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].dying != 0)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType != 7)
                continue;

            int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[167];
            if (DAT_UnitsState.units[unitID].tribeID == tribeID)
                continue;

            DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
        }
    }
}
}
