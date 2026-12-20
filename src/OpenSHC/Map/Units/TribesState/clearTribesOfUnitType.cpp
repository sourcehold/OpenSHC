#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525C80
        // FUNCTION: STRONGHOLDCRUSADER 0x00525870
        void TribesState::clearTribesOfUnitType(int playerID, int unitType)
        {
            char clearedTribes[OPENSHC_MAX_TRIBES];
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(clearedTribes), '\0', clearedTribes);
            for (int unitID = 1; unitID < (int)DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].owner == playerID
                    && DAT_UnitsState.units[unitID].ifSelectedThenPlayerID != 0) {
                    if (DAT_UnitsState.units[unitID].unitType == unitType) {
                        this->removeUnitFromThisTribeIfInTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
                        DAT_UnitsState.units[unitID].ifSelectedThenPlayerID = 0;
                        DAT_UnitsState.unitCountOfSelection[playerID] -= 1;
                    }
                    clearedTribes[DAT_UnitsState.units[unitID].tribeID] = 1;
                }
            }
            for (int tribeID = 1; tribeID < (int)sizeof(clearedTribes); ++tribeID) {
                if (this->tribes[tribeID].tribeState == 2) {
                    if (this->tribes[tribeID].selectionTargetUnitID == -1) {
                        this->setTargetUnitForTribe(tribeID);
                    }
                    this->setWhetherTribeContainsAnyUnits(tribeID);
                }
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
