#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // The statistics are recomputed over all selected units of playerID, not over the tribe members.
        // maxUnitCount (uint) is compared signed (jle at 0x522B28).
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522E80
        // FUNCTION: STRONGHOLDCRUSADER 0x00522B00
        void TribesState::addUnitToTribeAndUpdateTribeMovementSpeed(int playerID, uint unitID, int tribeID)
        {
            int maxSpeed = 0;
            int healthSum = 0;
            int minSpeed = 100;
            this->addUnitToTribe(unitID, tribeID);
            for (int i = 1; i < (int)DAT_UnitsState.maxUnitCount; ++i) {
                if (DAT_UnitsState.units[i].logicalState == ULS_NORMAL && DAT_UnitsState.units[i].dying == 0
                    && DAT_UnitsState.units[i].ifSelectedThenPlayerID == playerID) {
                    if (DAT_UnitsState.units[i].movementSpeed < minSpeed) {
                        minSpeed = DAT_UnitsState.units[i].movementSpeed;
                    }
                    if (DAT_UnitsState.units[i].movementSpeed > maxSpeed) {
                        maxSpeed = DAT_UnitsState.units[i].movementSpeed;
                    }
                    healthSum += DAT_UnitsState.units[i].healthPercentage;
                }
            }
            this->tribes[tribeID].size2Unk = this->tribes[tribeID].size;
            if (this->tribes[tribeID].size > 0) {
                this->tribes[tribeID].minimumMovementSpeed = (short)minSpeed;
                this->tribes[tribeID].movementSpeed = (short)minSpeed;
                this->tribes[tribeID].maximumMovementSpeed = (short)maxSpeed;
                this->tribes[tribeID].unitsHealthPercentage = (short)(healthSum / this->tribes[tribeID].size);
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
