#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_NORTHEAST;
    using OpenSHC::Map::Enums::CD_NORTHWEST;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_SOUTHEAST;
    using OpenSHC::Map::Enums::CD_SOUTHWEST;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6EB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6B20
    void TileMapState::setupMovementDirectionTranslationMatrix()
    {
        int width = 2;
        for (int row = 0, offsetIndex = 0; width < MC_MAP_XY_LIMIT; row++, width += 2, offsetIndex += CD_UPPER_LIMIT) {
            int* const offsets = this->directionTranslationMatrix[0] + offsetIndex;
            offsets[CD_NORTH] = 1 - width;
            offsets[CD_NORTHEAST] = 2 - width;
            offsets[CD_EAST] = 1;
            offsets[CD_SOUTHEAST] = width + 2;
            offsets[CD_SOUTH] = width + 1;
            offsets[CD_SOUTHWEST] = width;
            offsets[CD_WEST] = -1;
            offsets[CD_NORTHWEST] = -width;
            this->yArray1[row] = width;
        }

        int (&upperMiddle)[CD_UPPER_LIMIT] = this->directionTranslationMatrix[MC_MAP_XY_LIMIT / 2 - 1];
        upperMiddle[CD_NORTH] = 1 - width;
        upperMiddle[CD_NORTHEAST] = 2 - width;
        upperMiddle[CD_EAST] = 1;
        upperMiddle[CD_SOUTHEAST] = width + 1;
        upperMiddle[CD_SOUTH] = width;
        upperMiddle[CD_SOUTHWEST] = width - 1;
        upperMiddle[CD_WEST] = -1;
        upperMiddle[CD_NORTHWEST] = -width;
        this->yArray1[MC_MAP_XY_LIMIT / 2 - 1] = width;
        int (&lowerMiddle)[CD_UPPER_LIMIT] = this->directionTranslationMatrix[MC_MAP_XY_LIMIT / 2];
        lowerMiddle[CD_NORTH] = -width;
        lowerMiddle[CD_NORTHEAST] = 1 - width;
        lowerMiddle[CD_EAST] = 1;
        lowerMiddle[CD_SOUTHEAST] = width;
        lowerMiddle[CD_SOUTH] = width - 1;
        lowerMiddle[CD_SOUTHWEST] = width - 2;
        lowerMiddle[CD_WEST] = -1;
        lowerMiddle[CD_NORTHWEST] = -1 - width;
        this->yArray1[MC_MAP_XY_LIMIT / 2] = width;

        for (int row = MC_MAP_XY_LIMIT / 2 + 1, lowerWidth = width - 2,
                 offsetIndex = (MC_MAP_XY_LIMIT / 2 + 1) * CD_UPPER_LIMIT;
            lowerWidth > 0; row++, lowerWidth -= 2, offsetIndex += CD_UPPER_LIMIT) {
            int* const offsets = this->directionTranslationMatrix[0] + offsetIndex;
            offsets[CD_NORTH] = -1 - lowerWidth;
            offsets[CD_NORTHEAST] = -lowerWidth;
            offsets[CD_EAST] = 1;
            offsets[CD_SOUTHEAST] = lowerWidth;
            offsets[CD_SOUTH] = lowerWidth - 1;
            offsets[CD_SOUTHWEST] = lowerWidth - 2;
            offsets[CD_WEST] = -1;
            offsets[CD_NORTHWEST] = -2 - lowerWidth;
            this->yArray1[row] = lowerWidth;
        }
    }

}
}
