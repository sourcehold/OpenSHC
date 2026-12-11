#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004B5F70
    void MinimapViewState::locatePlayerKeepPositionsOnMinimap(uint flags, int widthFactor, int heightFactor)
    {
        int orientationOffset = 8;
        int scale = 1;
        int firstRow = 0;
        int divisor = 2;
        for (int player = 0; player < countof(this->DAT_MapU4B64.keepPositions); ++player) {
            this->DAT_MapU4B64.keepPositions[player].x = -1;
            this->DAT_MapU4B64.keepPositions[player].y = -1;
        }
        if ((flags & 4) != 0) {
            scale = 2;
        }
        int const columns = 400 / widthFactor * scale;
        int const lastRow = scale * 200;
        if (DAT_TileMapState::instance.mapSize <= 200) {
            firstRow = 100;
            divisor = 1;
        }
        int const viewportHeight = DAT_ViewportRenderState::instance.viewportState.viewportHeight;
        // the other row parity read on its own (as viewportHeight + 1, the compiler recomputes it and loses the match)
        int const otherParity = DAT_ViewportRenderState::instance.viewportState.viewportHeight + 1;
        int rowParity = otherParity;
        if (DAT_TileMapState::instance.mapOrientation != 0) {
            if (DAT_TileMapState::instance.mapOrientation == 6) {
                orientationOffset = 80408;
            } else if (DAT_TileMapState::instance.mapOrientation == 4) {
                orientationOffset = 160808;
            } else if (DAT_TileMapState::instance.mapOrientation == 2) {
                orientationOffset = 241208;
            }
        }
        int const firstColumn = firstRow / 2;
        int rowBase = firstColumn * 401 + orientationOffset + 1;
        for (int row = firstRow; row < lastRow - firstRow; ++row) {
            // the screen tile rows are staggered: every other row is half a tile in and one tile longer
            int rowX;
            int rowLength;
            if (rowParity == otherParity) {
                rowParity = viewportHeight;
                rowX = widthFactor / 2;
                rowLength = 200;
            } else {
                rowParity = otherParity;
                rowX = 0;
                rowLength = 201;
            }
            if (0 <= row) {
                if (400 <= row) {
                    return;
                }
                if (scale != 2 || (row * heightFactor & 1) == 0) {
                    int const lastColumn = columns / divisor - firstColumn;
                    // the start recomputed from firstRow, not firstColumn: the original subtracts the two copies
                    for (int column = firstRow / 2; column < lastColumn; ++column) {
                        int const x = (column - firstColumn) * widthFactor + rowX;
                        int const buildingID
                            = DAT_TileMapState::instance.BuildingLayer[DAT_ViewportRenderState::instance
                                    .screenPointToTileNumber[column + rowBase]];
                        if (buildingID != 0) {
                            int const type = DAT_BuildingsState::instance.buildings[buildingID].buildingType;
                            if (OpenSHC::Map::Buildings::BT_MANORHOUSE <= type
                                && type <= OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                                int const owner = DAT_BuildingsState::instance.buildings[buildingID].owner;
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
            rowBase += rowLength;
        }
    }

}
}
