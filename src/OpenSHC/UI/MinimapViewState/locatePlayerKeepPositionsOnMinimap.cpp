#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Enums/ViewportConstants.hpp"
#include "OpenSHC/UI/Enums/MinimapDrawFlags.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B60E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B5F70
    void MinimapViewState::locatePlayerKeepPositionsOnMinimap(uint flags, int widthFactor, int heightFactor)
    {
        int orientationOffset = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_START;
        int scale = 1;
        int firstRow = 0;
        int divisor = 2;
        for (int player = 0; player < countof(this->DAT_MapU4B64.keepPositions); ++player) {
            this->DAT_MapU4B64.keepPositions[player].x = -1;
            this->DAT_MapU4B64.keepPositions[player].y = -1;
        }
        if ((flags & OpenSHC::UI::Enums::MDF_HALF_SIZE) != 0) {
            scale = 2;
        }
        int const columns = OpenSHC::Map::MC_MAP_XY_LIMIT / widthFactor * scale;
        int const lastRow = scale * OpenSHC::Map::MC_MAP_SIZE_200;
        if (DAT_TileMapState.mapSize <= OpenSHC::Map::MC_MAP_SIZE_200) {
            firstRow = (OpenSHC::Map::MC_MAP_XY_LIMIT - OpenSHC::Map::MC_MAP_SIZE_200) / 2;
            divisor = 1;
        }
        int const viewportHeight = DAT_ViewportRenderState.viewportState.viewportHeight;
        // the other row parity read on its own (as viewportHeight + 1, the compiler recomputes it and loses the match)
        int const otherParity = DAT_ViewportRenderState.viewportState.viewportHeight + 1;
        int rowParity = otherParity;
        // screenPointToTileNumber holds one table per orientation
        if (DAT_TileMapState.mapOrientation != OpenSHC::Map::Enums::MO_NORTH) {
            if (DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                orientationOffset = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_START
                    + OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_SIZE;
            } else if (DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                orientationOffset = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_START
                    + 2 * OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_SIZE;
            } else if (DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                orientationOffset = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_START
                    + 3 * OpenSHC::Rendering::Enums::VC_SCREEN_POINT_TABLE_SIZE;
            }
        }
        int const firstColumn = firstRow / 2;
        int rowBase = firstColumn
                * (OpenSHC::Rendering::Enums::VC_SCREEN_POINT_SHORT_ROW
                    + OpenSHC::Rendering::Enums::VC_SCREEN_POINT_LONG_ROW)
            + orientationOffset + 1;
        // the row's length is declared out here for the step: advancing rowBase there, after ++row, stores the
        // row counter first at the loop's end, as the original does
        int rowLength;
        for (int row = firstRow; row < lastRow - firstRow; ++row, rowBase += rowLength) {
            // the screen tile rows are staggered: every other row starts half a tile in and has one entry less in
            // the screen tile table
            int rowX;
            if (rowParity == otherParity) {
                rowParity = viewportHeight;
                rowX = widthFactor / 2;
                rowLength = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_SHORT_ROW;
            } else {
                rowParity = otherParity;
                rowX = 0;
                rowLength = OpenSHC::Rendering::Enums::VC_SCREEN_POINT_LONG_ROW;
            }
            if (0 <= row) {
                if (OpenSHC::Map::MC_MAP_XY_LIMIT <= row) {
                    return;
                }
                if (scale != 2 || (row * heightFactor & 1) == 0) {
                    int const lastColumn = columns / divisor - firstColumn;
                    // the start recomputed from firstRow, not firstColumn: the original subtracts the two copies
                    for (int column = firstRow / 2; column < lastColumn; ++column) {
                        int const buildingID
                            = DAT_TileMapState
                                  .BuildingLayer[DAT_ViewportRenderState.screenPointToTileNumber[column + rowBase]];
                        // after the building lookup: computed first, the column start is reloaded for all three uses
                        int const x = (column - firstColumn) * widthFactor + rowX;
                        if (buildingID != 0) {
                            int const type = DAT_BuildingsState.buildings[buildingID].buildingType;
                            if (OpenSHC::Map::Buildings::BT_MANORHOUSE <= type
                                && type <= OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                                int const owner = DAT_BuildingsState.buildings[buildingID].owner;
                                if (this->DAT_MapU4B64.keepPositions[owner - 1].x == -1) {
                                    int const y = (row - firstRow) * heightFactor;
                                    int keepX;
                                    int keepY;
                                    if (scale == 1) {
                                        keepX = x;
                                        keepY = y;
                                    } else {
                                        keepX = x / scale;
                                        keepY = y / scale;
                                    }
                                    this->DAT_MapU4B64.keepPositions[owner - 1].x = keepX;
                                    this->DAT_MapU4B64.keepPositions[owner - 1].y = keepY;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

}
}
