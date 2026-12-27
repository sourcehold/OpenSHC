#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053DC70
        // FUNCTION: STRONGHOLDCRUSADER 0x0053D850
        void UnitsState::resumeMovementAfterInterruption(int unitID)
        {
            if (this->units[unitID].dying) {
                return;
            }
            if (this->units[unitID].logicalState == OpenSHC::Map::Units::ULS_REMOVE) {
                return;
            }
            short _destinationY = this->units[unitID].requestedDestinationY;
            short _destinationX = this->units[unitID].requestedDestinationX;
            this->units[unitID].state = this->units[unitID].state_3;
            this->units[unitID].movementStatus = 0;
            this->setDestinationForUnit(unitID, _destinationX, _destinationY, 0);
            this->changeDestinationByLeftover(unitID);
            if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_LIONSHWOLF
                && this->units[unitID].unitType != OpenSHC::Map::Units::UT_CAGEDOG) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }

    }
}
}
