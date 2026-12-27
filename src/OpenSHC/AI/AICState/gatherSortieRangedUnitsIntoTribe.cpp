#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC970
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC720
    void AICState::gatherSortieRangedUnitsIntoTribe(int playerID)
    {
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (DAT_UnitsState.units[unitID].owner != playerID)
                continue;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL)
                continue;
            if (DAT_UnitsState.units[unitID].dying != 0)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType != 6)
                continue;

            int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[166];
            if (DAT_UnitsState.units[unitID].tribeID == tribeID)
                continue;

            DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
        }
    }
}
}
