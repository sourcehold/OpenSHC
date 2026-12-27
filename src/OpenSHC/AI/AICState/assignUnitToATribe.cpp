#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D2A10
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2660
    void AICState::assignUnitToATribe(int unitID)
    {
        int const owner = DAT_UnitsState.units[unitID].owner;
        if (DAT_GameState.playerDataArray[owner].aiType == AITA_NULL)
            return;

        AIVUnitType aivUnitType;
        if (DAT_GameState.playerDataArray[owner].aivCurrentPauseIndex == 1
            && DAT_GameState.playerDataArray[owner].aivPauses[DAT_GameState.playerDataArray[owner].aivCurrentPauseIndex]
                > 0)
            aivUnitType = this->getUnitTypeIndexForUnitID(unitID, 1);
        else
            aivUnitType = this->getUnitTypeIndexForUnitID(unitID, 0);
        DAT_UnitsState.units[unitID].aiUnitBehaviourType = 1;
        int tribeID;
        if (DAT_GameState.playerDataArray[owner].aivUnitLocationSlotLocationCount[aivUnitType] <= 0) {
            if (this->unitIDIsRangedOrArmored(unitID) != 0)
                tribeID = this->createTribeForUnitType(owner, 0);
            else
                tribeID = this->createTribeForUnitType(owner, 1);
        } else {
            tribeID = this->smallestTribeOfUnitType(owner, aivUnitType);
        }
        DAT_TribesState.addUnitToTribe(unitID, tribeID);
    }
}
}
