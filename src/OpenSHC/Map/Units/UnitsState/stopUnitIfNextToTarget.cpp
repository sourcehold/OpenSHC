#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534660
        // FUNCTION: STRONGHOLDCRUSADER 0x00534240
        int UnitsState::stopUnitIfNextToTarget(int unitID)
        {
            BOOLEnum _found = FALSE;
            if (this->units[unitID].targetedBuildingTile == 0) {
                return 0;
            }
            if (this->units[unitID].isLargeUnit == 0) {
                return 0;
            }
            uint _tile;
            for (int direction = 0; direction < 8; ++direction) {
                _tile = DAT_TileMapState.directionTranslationMatrix[this->units[unitID].y][direction]
                    + this->units[unitID].tile;
                if (_tile == this->units[unitID].targetedBuildingTile) {
                    _found = TRUE;
                    break;
                }
            }
            if (!_found) {
                /* The original does not leave this loop once it has found the target two tiles away, so the tile
                   tested below is always the one in the last direction. */
                for (int direction = 0; direction < 8; ++direction) {
                    _tile = DAT_TileMapState.directionTranslationMatrix[this->units[unitID].y][direction]
                        + this->units[unitID].tile;
                    int const _neighbourY
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                        + this->units[unitID].y;
                    for (int secondDirection = 0; secondDirection < 8; ++secondDirection) {
                        if (DAT_TileMapState.directionTranslationMatrix[_neighbourY][secondDirection] + _tile
                            == this->units[unitID].targetedBuildingTile) {
                            _found = TRUE;
                            break;
                        }
                    }
                }
                if (!_found) {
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
