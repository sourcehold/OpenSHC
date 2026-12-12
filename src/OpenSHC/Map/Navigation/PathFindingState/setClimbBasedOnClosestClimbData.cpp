#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CDT_LADDER;

        /*
          called when pathfinding with walls
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A4930
        int PathFindingState::setClimbBasedOnClosestClimbData(int unitID, int ladderWallGroup, int ladderArea)
        {
            int _usable;
            int _fromY;
            int _fromX;
            int _candidateDirection;
            int _climbDataID;
            int _bestClimbDataID;
            int _minDistance;
            int _bestDirection;
            int _distance;
            _minDistance = 1000;
            _bestClimbDataID = 0;
            _bestDirection = 0;
            if (this->field_0xc0 == 0) {
                return 200;
            }
            for (int _climbDataID1 = 1; _climbDataID1 < this->maxClimbDataCount; _climbDataID1++) {
                if (this->climbData[_climbDataID1].canBeUsed == TRUE
                    && this->climbData[_climbDataID1].isRecognizedByPathfinding != FALSE) {
                    _usable
                        = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::checkUnitHasPropertyBasedOnUnitType,
                            DAT_UnitsState::ptr)(unitID, this->climbData[_climbDataID1].type);
                    if (_usable != 0 && this->climbData[_climbDataID1].type == CDT_LADDER) {
                        // a ladder from the wall group down to the ladder area, or the reverse
                        BOOLEnum candidate = FALSE;
                        if (this->climbData[_climbDataID1].area == ladderWallGroup) {
                            _candidateDirection = 0;
                            if (this->climbData[_climbDataID1].wallGroupAreaID == ladderArea) {
                                _fromY = this->climbData[_climbDataID1].bottomYPosition;
                                _fromX = this->climbData[_climbDataID1].bottomXPosition;
                                candidate = TRUE;
                            }
                        } else if (this->climbData[_climbDataID1].area == ladderArea) {
                            _candidateDirection = 1;
                            if (this->climbData[_climbDataID1].wallGroupAreaID == ladderWallGroup) {
                                _fromY = this->climbData[_climbDataID1].topYPosition;
                                _fromX = this->climbData[_climbDataID1].topXPosition;
                                candidate = TRUE;
                            }
                        }
                        if (candidate) {
                            MACRO_CALL_MEMBER(
                                OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                                DAT_DirectionAlgorithmState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                                DAT_UnitsState::instance.units[unitID].y, _fromX, _fromY);
                            _distance = DAT_DirectionAlgorithmState::instance.distanceHigh
                                + this->climbData[_climbDataID1].numberOfUnitsUsing * 8;
                            if (_distance < _minDistance) {
                                _minDistance = _distance;
                                _bestClimbDataID = _climbDataID1;
                                _bestDirection = _candidateDirection;
                                if (_candidateDirection == 0) {
                                    this->climbX = this->climbData[_climbDataID1].bottomXPosition;
                                    this->climbY = this->climbData[_climbDataID1].bottomYPosition;
                                } else {
                                    this->climbX = this->climbData[_climbDataID1].topXPosition;
                                    this->climbY = this->climbData[_climbDataID1].topYPosition;
                                }
                            }
                        }
                    }
                }
            }
            DAT_UnitsState::instance.units[unitID].climbDirection = _bestDirection;
            if (_bestClimbDataID == 0) {
                for (_climbDataID = 1; _climbDataID < countof(this->climbData); _climbDataID++) {
                    if (this->climbData[_climbDataID].canBeUsed == TRUE
                        && this->climbData[_climbDataID].isRecognizedByPathfinding != 0) {
                        _usable = MACRO_CALL_MEMBER(
                            OpenSHC::Map::Units::UnitsState_Func::checkUnitHasPropertyBasedOnUnitType,
                            DAT_UnitsState::ptr)(unitID, this->climbData[_climbDataID].type);
                        if (_usable != 0 && this->climbData[_climbDataID].buildingArea > 0) {
                            if (this->climbData[_climbDataID].area == ladderArea) {
                                this->climbX = this->climbData[_climbDataID].bottomXPosition;
                                this->climbY = this->climbData[_climbDataID].bottomYPosition;
                                return _climbDataID;
                            }
                            if (this->climbData[_climbDataID].wallGroupAreaID == ladderArea) {
                                this->climbX = this->climbData[_climbDataID].topXPosition;
                                this->climbY = this->climbData[_climbDataID].topYPosition;
                                return _climbDataID;
                            }
                        }
                    }
                }
            }
            return _bestClimbDataID;
        }

    }
}
}
