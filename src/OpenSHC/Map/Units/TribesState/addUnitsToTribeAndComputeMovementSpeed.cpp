#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/Enums/TribeInitialMoveState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522D40
        // FUNCTION: STRONGHOLDCRUSADER 0x005229C0
        void TribesState::addUnitsToTribeAndComputeMovementSpeed(int playerID, int tribeID)
        {
            int healthSum = 0;
            int minSpeed = 100;
            int maxSpeed = 0;
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL && !DAT_UnitsState.units[unitID].dying
                    && DAT_UnitsState.units[unitID].ifSelectedThenPlayerID == playerID) {
                    this->addUnitToTribe(unitID, tribeID);
                    if (DAT_UnitsState.units[unitID].movementSpeed < minSpeed) {
                        minSpeed = DAT_UnitsState.units[unitID].movementSpeed;
                    }
                    if (DAT_UnitsState.units[unitID].movementSpeed > maxSpeed) {
                        maxSpeed = DAT_UnitsState.units[unitID].movementSpeed;
                    }
                    healthSum += DAT_UnitsState.units[unitID].healthPercentage;
                }
            }
            short const size = this->tribes[tribeID].size;
            this->tribes[tribeID].size2Unk = size;
            if (size > 0) {
                int const selectionTargetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                this->tribes[tribeID].facingDirection_1 = DAT_UnitsState.units[selectionTargetUnitID].facingDirection;
                this->tribes[tribeID].facingDirection_2 = DAT_UnitsState.units[selectionTargetUnitID].facingDirection;
                this->tribes[tribeID].facingDirection_3 = DAT_UnitsState.units[selectionTargetUnitID].facingDirection;
                this->tribes[tribeID].movementRunUpTime = DAT_UnitsState.units[selectionTargetUnitID].movementRunUpTime;
                this->tribes[tribeID].maximumMovementSpeed = maxSpeed;
                this->tribes[tribeID].minimumMovementSpeed = minSpeed;
                this->tribes[tribeID].movementSpeed = minSpeed;
                this->tribes[tribeID].field_0x200 = 0;
                this->tribes[tribeID].field_0x202 = 0;
                this->tribes[tribeID].initialMoveOrderGiven = Map::Units::Enums::TIMS_NOT_GIVEN;
                this->tribes[tribeID].field_0x208 = 0;
                this->tribes[tribeID].unitsHealthPercentage = healthSum / size;
                this->tribes[tribeID].field_0x20c = 0;
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
