#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/MSVC_SecurityCookie.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0052F260
        void UnitsState::setMoveDelayForUnitsOnSameTiles(int unitID, int unitIDCurrentTilePosition)
        {
            short _unitIDArray[2010];
            int _lowestMovementSpeed = 20;
            this->units[unitID].unitOrderWhenOnSameTile = 0;
            if (this->units[unitID].unknownTestAgainst0_2) {
                return;
            }
            this->units[unitID].field_0x5a = 0;
            /* if current tile position is not occupied */
            if (DAT_TileMapState::instance.UnitLayer[unitIDCurrentTilePosition] == 0) {
                DAT_TileMapState::instance.UnitLayer[unitIDCurrentTilePosition] = unitID;
                this->units[unitID].nextUnitOnTheSameTile = 0;
                return;
            }
            /* if current tile position is occupied */
            BOOLEnum _isInserted = FALSE;
            int _unitIDOfAUnitOnSameTile = DAT_TileMapState::instance.UnitLayer[unitIDCurrentTilePosition];
            int _index;
            for (_index = 0; _index < 2000; ++_index) {
                if (unitID < _unitIDOfAUnitOnSameTile && !_isInserted) {
                    _unitIDArray[_index] = unitID;
                    ++_index;
                    _isInserted = TRUE;
                }
                _unitIDArray[_index] = _unitIDOfAUnitOnSameTile;
                _unitIDOfAUnitOnSameTile = this->units[_unitIDOfAUnitOnSameTile].nextUnitOnTheSameTile;
                if (_unitIDOfAUnitOnSameTile <= 0) {
                    break;
                }
            }
            ++_index;
            if (!_isInserted) {
                _unitIDArray[_index] = unitID;
                ++_index;
            }
            _unitIDArray[_index] = 0;
            int _previousUnitID = _unitIDArray[0];
            DAT_TileMapState::instance.UnitLayer[unitIDCurrentTilePosition] = _previousUnitID;
            this->units[_previousUnitID].unitOrderWhenOnSameTile = 0;
            for (int _order = 1; _order < 2001; ++_order) {
                int _nextUnitID = _unitIDArray[_order];
                this->units[_previousUnitID].nextUnitOnTheSameTile = _nextUnitID;
                _previousUnitID = _nextUnitID;
                if (_nextUnitID <= 0) {
                    break;
                }
                this->units[_nextUnitID].unitOrderWhenOnSameTile = _order;
            }
            // a do loop: as a for, MSVC unrolls the constant trip count (99.1% -> 37.6%)
            int _speedIndex = 0;
            do {
                int _sameTileUnitID = _unitIDArray[_speedIndex];
                if (_sameTileUnitID <= 0) {
                    break;
                }
                if (this->units[_sameTileUnitID].tunnelerFinishedDigging == 2
                    && this->units[_sameTileUnitID].movementSpeed < _lowestMovementSpeed) {
                    _lowestMovementSpeed = this->units[_sameTileUnitID].movementSpeed;
                }
                ++_speedIndex;
            } while (_speedIndex < 2000);
            // a do loop: as a for, MSVC unrolls the constant trip count (99.1% -> 37.6%)
            int _delayIndex = 0;
            do {
                int _sameTileUnitID = _unitIDArray[_delayIndex];
                if (_sameTileUnitID <= 0) {
                    break;
                }
                if (this->units[_sameTileUnitID].tunnelerFinishedDigging == 2
                    && this->units[_sameTileUnitID].moveDelay == 0) {
                    if (this->units[_sameTileUnitID].movementSpeed > _lowestMovementSpeed) {
                        this->units[_sameTileUnitID].moveDelay
                            = this->units[_sameTileUnitID].unitOrderWhenOnSameTile / 2 + 1;
                    } else {
                        _lowestMovementSpeed = 0;
                    }
                }
                ++_delayIndex;
            } while (_delayIndex < 2000);
        }

    }
}
}
