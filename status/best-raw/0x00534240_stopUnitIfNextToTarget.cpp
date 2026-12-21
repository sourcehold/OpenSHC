// Best raw score kept for SHC_3BB0A8C1_0x00534240 stopUnitIfNextToTarget: 70.3% (reccmp f4a5d223),
// source as of 8d5401640d (src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp). Replaced in
// bf897a0a3f by the structurally closer shared-flag form (raw 56.6, kind 0.950 -> 0.955, delta 4 -> 1). Not built: see status/best-raw/README.md.

#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00534240
        int UnitsState::stopUnitIfNextToTarget(int unitID)
        {
            uint _targetTile = this->units[unitID].targetedBuildingTile;
            if (_targetTile == 0) {
                return 0;
            }
            if (this->units[unitID].isLargeUnit == 0) {
                return 0;
            }
            int _unitTile = this->units[unitID].tile;
            uint _tile;
            bool _isAdjacent = false;
            for (int direction = 0; direction < 8; ++direction) {
                _tile = DAT_TileMapState.directionTranslationMatrix[this->units[unitID].y][direction] + _unitTile;
                if (_tile == _targetTile) {
                    _isAdjacent = true;
                    break;
                }
            }
            if (!_isAdjacent) {
                // Read through a reference, so this search loads the unit's y again as the original does.
                short const& _y = this->units[unitID].y;
                BOOLEnum _isNear = FALSE;
                /* The original does not leave this loop once it has found the target two tiles away, so the tile
                   tested below is always the one in the last direction. */
                for (int direction = 0; direction < 8; ++direction) {
                    _tile = DAT_TileMapState.directionTranslationMatrix[_y][direction] + _unitTile;
                    for (int secondDirection = 0; secondDirection < 8; ++secondDirection) {
                        if (DAT_TileMapState.directionTranslationMatrix
                                    [DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                                        + _y][secondDirection]
                                + _tile
                            == _targetTile) {
                            _isNear = TRUE;
                            break;
                        }
                    }
                }
                if (!_isNear) {
                    return 0;
                }
            }
            if ((DAT_TileMapState.LogicLayer[_tile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
            } else if (DAT_TileMapState.BuildingLayer[_tile] != 0) {
            } else {
                return -1;
            }
            this->makeUnitStopWalkingByClearingPathProgressState(unitID);
            return this->units[unitID].stepProgress >= 8;
        }

    }
}
}
