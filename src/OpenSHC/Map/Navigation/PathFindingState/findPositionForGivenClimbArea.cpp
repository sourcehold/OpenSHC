#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00497800
        // FUNCTION: STRONGHOLDCRUSADER 0x00497690
        void PathFindingState::findPositionForGivenClimbArea(int area, uint ySpace, uint y)
        {
            if (!DAT_ViewportRenderState.xyAreValid(ySpace, y)) {
                return;
            }
            int _baseTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + ySpace;
            for (int _directionIndex = 0; _directionIndex < 8; _directionIndex++) {
                int _direction = DAT_ClimbLogicDefinedData.DirectionArray[_directionIndex];
                if (DAT_TileMapState
                        .PathConnectionLayer[DAT_TileMapState.directionTranslationMatrix[y][_direction] + _baseTile]
                    == area) {
                    this->climbX
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset + ySpace;
                    this->climbY
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset + y;
                    return;
                }
            }
        }

    }
}
}
