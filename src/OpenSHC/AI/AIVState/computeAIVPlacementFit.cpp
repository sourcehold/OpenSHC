#include "../AIVState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // returns the lowest AIV step (minus one) that can not be placed, 999999 is a perfect fit
    // FUNCTION: STRONGHOLDCRUSADER 0x004EF8C0
    int AIVState::computeAIVPlacementFit(int playerID)
    {
        int minSteps = 1000000;
        DAT_TileMapState.buildingPlacementProperty_7 = 0;
        DAT_TileMapState.buildingPlacementProperty_6 = 0;
        DAT_TileMapState.buildingPlacementProperty_5 = 0;
        DAT_TileMapState.buildingPlacementProperty_3 = 0;
        for (int y = 0, index = 0; y < 100; ++y) {
            for (int x = 0; x < 100; ++x, ++index) {
                int const type = this->constructions[index];
                if (type == 0) {
                    continue;
                }
                if (type == 1) {
                    this->isHandled[index] = 1;
                    continue;
                }
                MappersEnum const mapper
                    = this->convertAIVBuildingTypeToCommandBuildingType((AIV::AIVBuildingType2)type);
                DAT_TileMapState.buildingHeightLimit
                    = DAT_BuildingDefinedData.BuildingPlacement_HeightLimit[DAT_BuildingsState
                            .convertCommandBuildingTypeToBuildingType(mapper)];
                DAT_TileMapState.buildingMaxHeightDifference
                    = DAT_BuildingDefinedData.BuildingPlacement_MaxHeightDifference[DAT_BuildingsState
                            .convertCommandBuildingTypeToBuildingType(mapper)];
                ++this->buildingCounter;
                uint const realX = this->aivs[playerID].keepXOffset + x;
                uint const realY = this->aivs[playerID].keepYOffset + y;
                if (realX > OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1 || realY > OpenSHC::Map::MC_MAP_XY_LIMIT_MIN_1
                    || !DAT_ViewportRenderState
                        .DAT_BinaryTileMap400x400[realY * OpenSHC::Map::MC_MAP_XY_LIMIT + realX]) {
                    continue;
                }
                int const tile = DAT_ViewportRenderState.translationMatrix[realY].addXgetTile + realX;
                DAT_TileMapState.storeMinAndMaxHeightOfArea(realX, realY, 1);
                if (DAT_TileMapState.isBuildingPlacementAllowedAtTile(tile, 0, mapper, 0)) {
                    this->isHandled[index] = 1;
                    // steps is accessed as a flat 100 * 100 array
                    if (this->steps[0][index] < minSteps) {
                        minSteps = this->steps[0][index];
                    }
                    ++this->invalidTileCounter;
                }
            }
        }
        return minSteps - 1;
    }

}
}
