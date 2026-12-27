#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005349C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005345A0
        int UnitsState::findEligibleUnitByTimeAndLocation(
            int unitID, int playerID, int unitXPosition, int unitYPosition, int zero1, int zero2)
        {
            int _bestUnitID = 0;
            int _bestScore = 0;
            for (int _candidateUnitID = 1; _candidateUnitID < this->maxUnitCount; ++_candidateUnitID) {
                if (this->units[_candidateUnitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[_candidateUnitID].dying) {
                    continue;
                }
                if (this->units[_candidateUnitID].owner != playerID) {
                    continue;
                }
                if (DAT_UnitPropertiesDefinedData.SomeUnitStatMatrix5[this->units[_candidateUnitID].unitType] != 0) {
                    continue;
                }
                if (_candidateUnitID == unitID) {
                    continue;
                }
                if (zero2 == 1) {
                    if (this->units[_candidateUnitID].idleActivityType != 1) {
                        continue;
                    }
                } else if (zero2 == 10) {
                    if (this->units[_candidateUnitID].idleActivityType != 10) {
                        continue;
                    }
                }
                // signed shift in the original (0x00534636 sar)
                int _score
                    = (int)(DAT_GameCore.mapTimeInTicks - this->units[_candidateUnitID].lastInteractionPickTick) >> 5;
                if (zero1 != 0) {
                    int _distance = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        unitXPosition, unitYPosition, this->units[_candidateUnitID].x, this->units[_candidateUnitID].y);
                    _score -= (_distance / 4);
                }
                if (_score > _bestScore) {
                    _bestScore = _score;
                    _bestUnitID = _candidateUnitID;
                }
            }
            if (_bestUnitID != 0) {
                this->units[_bestUnitID].lastInteractionPickTick = DAT_GameCore.mapTimeInTicks;
                return _bestUnitID;
            }
            return 0;
        }

    }
}
}
