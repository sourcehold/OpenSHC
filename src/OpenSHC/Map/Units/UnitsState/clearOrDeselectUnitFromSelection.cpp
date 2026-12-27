#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537110
        // FUNCTION: STRONGHOLDCRUSADER 0x00536CF0
        void UnitsState::clearOrDeselectUnitFromSelection(int playerID, int unitID, int unitType)
        {
            if (unitID == -1) {
                DAT_TribesState.clearTribesOfUnitType(playerID, unitType);
                return;
            }
            if (unitID == -2) {
                DAT_TribesState.clearTribesNotOfUnitType(playerID, unitType);
                return;
            }
            if (unitID != 0) {
                if (this->units[unitID].tribeID != 0) {
                    DAT_TribesState.removeUnitFromTribe(unitID, this->units[unitID].tribeID);
                }
                if (this->units[unitID].ifSelectedThenPlayerID != 0) {
                    this->units[unitID].ifSelectedThenPlayerID = 0;
                    --this->unitCountOfSelection[playerID];
                }
                return;
            }
            this->unitCountOfSelection[playerID] = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].owner == playerID) {
                    this->units[DAT_CurrentUnitSlotID].ifSelectedThenPlayerID = 0;
                }
            }
        }

    }
}
}
