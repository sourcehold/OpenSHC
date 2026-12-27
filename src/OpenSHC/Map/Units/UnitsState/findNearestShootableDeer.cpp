#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537CA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00537880
        int UnitsState::findNearestShootableDeer(int unitID)
        {
            int _bestDistance = 100000;
            int _bestUnitID = 0;
            int _shooterX = this->units[unitID].x;
            int _shooterY = this->units[unitID].y;
            int _minimumDistance = HUDS_PREFERRED_MIN_DISTANCE;
            for (;;) {
                for (int _deerUnitID = 1; _deerUnitID < this->maxUnitCount; ++_deerUnitID) {
                    if (this->units[_deerUnitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                        continue;
                    }
                    if (this->units[_deerUnitID].dying != 0) {
                        continue;
                    }
                    if (this->units[_deerUnitID].owner != 0) {
                        continue;
                    }
                    if (this->units[_deerUnitID].unitType != OpenSHC::Map::Units::UT_ANTELOPESHDEER) {
                        continue;
                    }
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        _shooterX, _shooterY, this->units[_deerUnitID].x, this->units[_deerUnitID].y);
                    if (DAT_DirectionAlgorithmState.distanceHigh <= _minimumDistance) {
                        continue;
                    }
                    if (DAT_DirectionAlgorithmState.distanceHigh < HUDS_SHOT_CHECK_RANGE) {
                        int _shotResult = DAT_EntityState.computeLineOfSightDistanceEitherDirection(
                            this->units[unitID].microXPosition, this->units[unitID].microYPosition,
                            this->units[unitID].buildingHeight + PAIM_SHOOTER_HEIGHT
                                + this->units[unitID].terrainOrClimbHeight,
                            this->units[_deerUnitID].microXPosition, this->units[_deerUnitID].microYPosition,
                            this->units[_deerUnitID].terrainOrClimbHeight + PAIM_TARGET_UNIT_HEIGHT
                                + this->units[_deerUnitID].buildingHeight);
                        if (_shotResult <= 0) {
                            continue;
                        }
                        if (_shotResult > HUDS_MAX_SHOT_DISTANCE) {
                            continue;
                        }
                    }
                    if (DAT_DirectionAlgorithmState.distanceHigh < _bestDistance) {
                        _bestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                        _bestUnitID = _deerUnitID;
                    }
                }
                if (_bestUnitID != 0 || _minimumDistance != HUDS_PREFERRED_MIN_DISTANCE) {
                    return _bestUnitID;
                }
                _minimumDistance = HUDS_FALLBACK_MIN_DISTANCE;
            }
        }
    }
}
}
