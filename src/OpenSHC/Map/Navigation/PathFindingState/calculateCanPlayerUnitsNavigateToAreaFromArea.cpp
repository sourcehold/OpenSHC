#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          maybe fromArea is the third argument, and toArea is the second?   decompilerscript: committed: 2025-01-30
          21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A5320
        int PathFindingState::calculateCanPlayerUnitsNavigateToAreaFromArea(
            int playerID, dword fromArea, dword toArea, int permitClimb)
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
                int visited;
            } _candidates[200];
            if (fromArea == toArea) {
                return fromArea;
            }
            _reachedCount = 0;
            if (toArea == 0) {
                return 0;
            }
            if (fromArea == 0) {
                return 0;
            }
            this->DAT_Test_likely++;
            _candidateCount = 0;
            _readIndex = 0;
            for (_index = 1; _index < this->maxClimbDataCount; _index++) {
                if (this->climbData[_index].canBeUsed != 1 || this->climbData[_index].isRecognizedByPathfinding == 0) {
                    continue;
                }
                if (this->climbData[_index].type == 1) {
                    if (permitClimb == 0) {
                        continue;
                    }
                } else if (permitClimb == 2) {
                    continue;
                }
                if (playerID != 0
                    && DAT_GameState::instance.mapAndTime.playerTeams[this->climbData[_index].owner]
                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                    && DAT_BuildingsState::instance.buildings[this->climbData[_index].buildingID].field_0x2c6 == 0) {
                    continue;
                }
                _candidates[_candidateCount].visited = 0;
                _candidates[_candidateCount].climbIndex = _index;
                _candidateCount++;
            }
            // first without ladders
            this->field_0xc0 = 0;
            if (_candidateCount > 0) {
                for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                    _climbIndex = _candidates[_candidate].climbIndex;
                    if (this->climbData[_climbIndex].type == 1) {
                        continue;
                    }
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
                        _candidates[_candidate].visited = 1;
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
                        _candidates[_candidate].visited = 1;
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
                        _candidates[_candidate].visited = 1;
                        _reachedAreas[_reachedCount] = _second;
                        _reachedCount++;
                    }
                }
                if (_reachedCount > 0) {
                    do {
                        _area = _reachedAreas[_readIndex];
                        _readIndex++;
                        for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                            if (_candidates[_candidate].visited == 1) {
                                continue;
                            }
                            _climbIndex = _candidates[_candidate].climbIndex;
                            if (this->climbData[_climbIndex].type == 1) {
                                continue;
                            }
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
                                _candidates[_candidate].visited = 1;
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
                                _candidates[_candidate].visited = 1;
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
                                _candidates[_candidate].visited = 1;
                                _reachedAreas[_reachedCount] = _second;
                                _reachedCount++;
                            }
                        }
                    } while (_readIndex < _reachedCount);
                }
            }
            // then with them
            this->field_0xc0 = 1;
            DAT_PathFindingState::instance.field_0x98 = 1;
            for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                _climbIndex = _candidates[_candidate].climbIndex;
                _other = this->climbData[_climbIndex].area;
                _candidates[_candidate].visited = 0;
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
                    _candidates[_candidate].visited = 1;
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
                    _candidates[_candidate].visited = 1;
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
                    _candidates[_candidate].visited = 1;
                    _reachedAreas[_reachedCount] = _second;
                    _reachedCount++;
                }
            }
            while (_readIndex < _reachedCount) {
                _area = _reachedAreas[_readIndex];
                _readIndex++;
                for (_candidate = 0; _candidate < _candidateCount; _candidate++) {
                    if (_candidates[_candidate].visited == 1) {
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
                        _candidates[_candidate].visited = 1;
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
                        _candidates[_candidate].visited = 1;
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
                        _candidates[_candidate].visited = 1;
                        _reachedAreas[_reachedCount] = _second;
                        _reachedCount++;
                    }
                }
            }
            DAT_PathFindingState::instance.field_0x98 = 0;
            return 0;
        }

    }
}
}
