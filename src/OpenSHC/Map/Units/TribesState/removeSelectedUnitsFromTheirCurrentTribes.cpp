#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525BA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00525790
        void TribesState::removeSelectedUnitsFromTheirCurrentTribes(int playerID)
        {
            char unitRemovedFromTribeByID[OPENSHC_MAX_TRIBES];
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(unitRemovedFromTribeByID), '\0', unitRemovedFromTribeByID);
            for (int unitID = 1; unitID < (int)DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL && DAT_UnitsState.units[unitID].dying == 0
                    && DAT_UnitsState.units[unitID].ifSelectedThenPlayerID == playerID) {
                    int const tribeID = DAT_UnitsState.units[unitID].tribeID;
                    if (tribeID > 0) {
                        this->removeUnitFromThisTribeIfInTribe(unitID, tribeID);
                        unitRemovedFromTribeByID[tribeID] = 1;
                    }
                }
            }
            for (int tribeID = 1; tribeID < (int)sizeof(unitRemovedFromTribeByID); ++tribeID) {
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
