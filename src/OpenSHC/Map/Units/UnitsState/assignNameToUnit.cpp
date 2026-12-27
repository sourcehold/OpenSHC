#include "../UnitsState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F2F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052EED0
        void UnitsState::assignNameToUnit(int unitID)
        {
            this->units[unitID].rng1_to_70 = 0;
            int _unitType = this->units[unitID].unitType;
            if (_unitType == OpenSHC::Map::Units::UT_COW) {
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 4) + 73;
                return;
            }
            if (_unitType == OpenSHC::Map::Units::UT_CHICKEN) {
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 4) + 77;
                return;
            }
            if (_unitType == OpenSHC::Map::Units::UT_HUNTERDOG) {
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 4) + 81;
                return;
            }
            if (_unitType == OpenSHC::Map::Units::UT_QUARRYOX) {
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 4) + 85;
                return;
            }
            if (_unitType == OpenSHC::Map::Units::UT_TANNER || _unitType == OpenSHC::Map::Units::UT_LADY
                || _unitType == OpenSHC::Map::Units::UT_MOTHER || _unitType == OpenSHC::Map::Units::UT_BREWER
                || (_unitType == OpenSHC::Map::Units::UT_CHILD && this->units[unitID].spriteID == 129)) {
                /* women */
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 20) + 52;
            } else {
                /* men */
                this->units[unitID].firstNameIndex = (SEC_RNG.currentNumber2 % 50) + 1;
            }
            SEC_RNG.nextRandomNumber2();
            this->units[unitID].rng1_to_70 = (SEC_RNG.currentNumber2 % 70) + 1;
            SEC_RNG.nextRandomNumber2();
        }

    }
}
}
