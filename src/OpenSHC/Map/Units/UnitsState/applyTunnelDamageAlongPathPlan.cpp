#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534550
        // FUNCTION: STRONGHOLDCRUSADER 0x00534130
        void UnitsState::applyTunnelDamageAlongPathPlan(uint unitID)
        {
            uint _xPosition = this->units[unitID].ladderExitXPosition;
            uint _yPosition = this->units[unitID].ladderExitYPosition;
            int _tile = this->units[unitID].previousTilePosition;
            for (int _stepIndex = 0; _stepIndex < this->units[unitID].totalSizeOfPathPlan; ++_stepIndex) {
                if ((DAT_TileMapState.LogicLayer[_tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_ROCKY | LogicHelpers::L_MARSH))
                    == 0) {
                    if (DAT_TileMapState.BuildingLayer[_tile] == 0
                        && (DAT_TileMapState.HeightLayer[_tile] < TUNC_LOW_GROUND_BELOW
                            || DAT_TileMapState.DefaultHeightLayer[_tile] < TUNC_LOW_GROUND_BELOW)) {
                        DAT_TileMapState.increaseHeightForTunnelWithBrush(
                            _tile, _xPosition, _yPosition, TUNC_CAVE_IN_HEIGHT_CHANGE);
                        DAT_TileMapState.HeightLayer[_tile] = 0;
                    } else {
                        DAT_TileMapState.processDamageToBuilding(_tile, _xPosition, _yPosition, TUNC_BUILDING_DAMAGE, 0,
                            DAT_UnitsState.units[unitID].owner, FALSE, 0);
                    }
                    DAT_PathFindingState.updateWalkAndPathLayer(1, _xPosition, _yPosition);
                }
                int const _packedDirections = (char)this->units[unitID].pathPlanStart[_stepIndex / 2];
                int _direction;
                if ((_stepIndex & 1) != 0) {
                    _direction = _packedDirections >> 4;
                } else {
                    _direction = _packedDirections & 15;
                }
                _xPosition += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset;
                _tile += DAT_TileMapState.directionTranslationMatrix[_yPosition][_direction];
                _yPosition += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset;
            }
        }

    }
}
}
