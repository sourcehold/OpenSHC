#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8IntXY.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8IntXY;

        /*
          WARNING: Enum "MappersEnum": Some values do not have unique names
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00497640
        // FUNCTION: STRONGHOLDCRUSADER 0x004974D0
        BOOL PathFindingState::findNeighbourTileThatCanServeAsClimbPointClosestToXY(
            uint ySpace, uint y, uint x2, uint y2)
        {
            if (!DAT_ViewportRenderState.xyAreValid(ySpace, y)) {
                return FALSE;
            }
            // empty arm: it keeps the early return inline behind the test
            if (!DAT_ViewportRenderState.xyAreValid(x2, y2)) {
            } else {
                BOOL _status = FALSE;
                int _minDistance = 1000;
                int _tile2 = DAT_ViewportRenderState.translationMatrix[y2].addXgetTile + x2;
                int _area1
                    = DAT_TileMapState
                          .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + ySpace];
                int _height2 = DAT_TileMapState.HeightLayer[_tile2];
                if (DAT_TileMapState.BuildingLayer[_tile2] != 0) {
                    // a building on the target tile raises it by the building's height
                    _height2
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[_tile2]);
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; ++_direction) {
                    int _candidate2 = DAT_TileMapState.directionTranslationMatrix[y2][_direction] + _tile2;
                    if (DAT_TileMapState.PathConnectionLayer[_candidate2] == _area1
                        && DAT_TileMapState.UnitLayer[_candidate2] == 0) {
                        // a free neighbour in the first tile's area: compare its total height with the target's
                        int _c2Height = DAT_TileMapState.HeightLayer[_candidate2];
                        if (DAT_TileMapState.BuildingLayer[_candidate2] != 0) {
                            _c2Height += DAT_BuildingsState.getBuildingHeightForBuildingID(
                                DAT_TileMapState.BuildingLayer[_candidate2]);
                        }
                        if (_height2 <= _c2Height + 16 && _height2 >= _c2Height - 16) {
                            // close enough in height to climb: keep the neighbour closest to (ySpace, y)
                            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(ySpace, y,
                                DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset + x2,
                                DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                                    + y2);
                            int _distance = DAT_DirectionAlgorithmState.distanceHigh;
                            if (_distance < _minDistance) {
                                _minDistance = _distance;
                                this->climbX
                                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                                    + x2;
                                this->climbY
                                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                                    + y2;
                                _status = TRUE;
                            }
                        }
                    }
                }
                return _status;
            }
            return FALSE;
        }

    }
}
}
