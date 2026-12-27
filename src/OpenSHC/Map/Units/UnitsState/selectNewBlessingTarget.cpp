#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534AF0
        // FUNCTION: STRONGHOLDCRUSADER 0x005346D0
        int UnitsState::selectNewBlessingTarget(int unitID)
        {
            int _bestUnitID = 0;
            int _highestPreference = 0;
            int _playerID = this->units[unitID].owner;
            int _x = this->units[unitID].x;
            int _y = this->units[unitID].y;
            for (int _targetUnitID = 1; _targetUnitID < this->maxUnitCount; ++_targetUnitID) {
                if (this->units[_targetUnitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[_targetUnitID].dying) {
                    continue;
                }
                if (this->units[_targetUnitID].owner != _playerID) {
                    continue;
                }
                if (DAT_UnitPropertiesDefinedData.NotBlessableUnits[this->units[_targetUnitID].unitType] != 0) {
                    continue;
                }
                if (this->units[_targetUnitID].blessedAmount >= PRBL_FULLY_BLESSED) {
                    continue;
                }
                int _preference = (PRBL_FULLY_BLESSED - this->units[_targetUnitID].blessedAmount) >> 6;
                int _distance = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    _x, _y, this->units[_targetUnitID].x, this->units[_targetUnitID].y);
                if (_distance > PRBL_RANGE) {
                    continue;
                }
                _preference += _distance / PRBL_DISTANCE_DIVISOR;
                if (_preference > _highestPreference) {
                    _highestPreference = _preference;
                    _bestUnitID = _targetUnitID;
                }
            }
            return _bestUnitID;
        }

    }
}
}
