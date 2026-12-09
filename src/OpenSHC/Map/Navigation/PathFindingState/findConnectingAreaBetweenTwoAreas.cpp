#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          Breadth-first search over the usable climb data, joining the areas each one connects (its own area, its wall
          group and its building's area). Returns the area through which toArea is reached from fromArea, fromArea
          itself when both are the same area, or 0 when no chain of climb data joins them. With a playerID only the
          climb data of that player's team, or on buildings with field_0x2c6 set, take part.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A58A0
        dword PathFindingState::findConnectingAreaBetweenTwoAreas(int playerID, dword fromArea, dword toArea)
        {
            int _candidateCount;
            int _readIndex;
            int _reachedCount;
            int _candidate;
            int _climbIndex;
            int _index;
            dword _area;
            int _other;
            int _second;
            dword _reachedAreas[200];
            struct {
                int climbIndex;
                BOOLEnum visited;
            } _candidates[200];
            if (fromArea == toArea) {
                return fromArea;
            }
            this->DAT_Test_gatehouse++;
            _reachedCount = 0;
            _candidateCount = 0;
            _readIndex = 0;
            for (_index = 1; _index < this->maxClimbDataCount; _index++) {
                if (this->climbData[_index].canBeUsed != TRUE || this->climbData[_index].isRecognizedByPathfinding == 0
                    || this->climbData[_index].type == OpenSHC::Map::Enums::CDT_LADDER) {
                    continue;
                }
                if (playerID != 0
                    && DAT_GameState::instance.mapAndTime.playerTeams[this->climbData[_index].owner]
                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                    && DAT_BuildingsState::instance.buildings[this->climbData[_index].buildingID].field_0x2c6 == 0) {
                    continue;
                }
                _candidates[_candidateCount].visited = FALSE;
                _candidates[_candidateCount].climbIndex = _index;
                _candidateCount++;
            }
            for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                _climbIndex = _candidates[_candidate].climbIndex;
                _other = this->climbData[_climbIndex].area;
                if (_other == toArea) {
                    _other = this->climbData[_climbIndex].wallGroupAreaID;
                    if (_other == fromArea) {
                        return toArea;
                    }
                    _second = this->climbData[_climbIndex].buildingArea;
                    if (_second == fromArea) {
                        return toArea;
                    }
                    _reachedAreas[_reachedCount] = _other;
                    _reachedCount++;
                    _candidates[_candidate].visited = TRUE;
                    if (_second > 0) {
                        _reachedAreas[_reachedCount] = _second;
                        _reachedCount++;
                    }
                } else if (this->climbData[_climbIndex].wallGroupAreaID == toArea) {
                    if (_other == fromArea) {
                        return toArea;
                    }
                    _second = this->climbData[_climbIndex].buildingArea;
                    if (_second == fromArea) {
                        return toArea;
                    }
                    _reachedAreas[_reachedCount] = _other;
                    _reachedCount++;
                    _candidates[_candidate].visited = TRUE;
                    if (_second > 0) {
                        _reachedAreas[_reachedCount] = _second;
                        _reachedCount++;
                    }
                } else if (this->climbData[_climbIndex].buildingArea == toArea) {
                    _second = this->climbData[_climbIndex].wallGroupAreaID;
                    if (_other == fromArea) {
                        return toArea;
                    }
                    if (_second == fromArea) {
                        return toArea;
                    }
                    _reachedAreas[_reachedCount] = _other;
                    _reachedCount++;
                    _candidates[_candidate].visited = TRUE;
                    _reachedAreas[_reachedCount] = _second;
                    _reachedCount++;
                }
            }
            if (_reachedCount <= 0) {
                return 0;
            }
            do {
                _area = _reachedAreas[_readIndex];
                _readIndex++;
                for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                    if (_candidates[_candidate].visited == TRUE) {
                        continue;
                    }
                    _climbIndex = _candidates[_candidate].climbIndex;
                    _other = this->climbData[_climbIndex].area;
                    if (_other == _area) {
                        _other = this->climbData[_climbIndex].wallGroupAreaID;
                        if (_other == fromArea) {
                            return _area;
                        }
                        _second = this->climbData[_climbIndex].buildingArea;
                        if (_second == fromArea) {
                            return _area;
                        }
                        _reachedAreas[_reachedCount] = _other;
                        _reachedCount++;
                        _candidates[_candidate].visited = TRUE;
                        if (_second > 0) {
                            _reachedAreas[_reachedCount] = _second;
                            _reachedCount++;
                        }
                    } else if (this->climbData[_climbIndex].wallGroupAreaID == _area) {
                        if (_other == fromArea) {
                            return _area;
                        }
                        _second = this->climbData[_climbIndex].buildingArea;
                        if (_second == fromArea) {
                            return _area;
                        }
                        _reachedAreas[_reachedCount] = _other;
                        _reachedCount++;
                        _candidates[_candidate].visited = TRUE;
                        if (_second > 0) {
                            _reachedAreas[_reachedCount] = _second;
                            _reachedCount++;
                        }
                    } else if (this->climbData[_climbIndex].buildingArea == _area) {
                        _second = this->climbData[_climbIndex].wallGroupAreaID;
                        if (_other == fromArea) {
                            return _area;
                        }
                        if (_second == fromArea) {
                            return _area;
                        }
                        _reachedAreas[_reachedCount] = _other;
                        _reachedCount++;
                        _candidates[_candidate].visited = TRUE;
                        _reachedAreas[_reachedCount] = _second;
                        _reachedCount++;
                    }
                }
            } while (_readIndex < _reachedCount);
            return 0;
        }

    }
}
}
