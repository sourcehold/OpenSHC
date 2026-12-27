#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

namespace OpenSHC {
namespace Rendering {

    using namespace OpenSHC::Map;

    // half the map width, the widest rows of the diamond
    enum { HALF_MAP = MC_MAP_XY_LIMIT / 2 };

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E23E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004E2050
    void ViewportRenderState::setTileSystemMemoryLookupArrays()
    {
        int tileNumber = 0;
        int rowFirstColumn = HALF_MAP - 1;
        int rowWidth = 2;
        int tileGrid[MC_MAP_XY_LIMIT * MC_MAP_XY_LIMIT];
        for (int i = 0; i < countof(tileGrid); ++i) {
            tileGrid[i] = 0;
        }

        // the map is a diamond: rows grow by two tiles down to the middle, then shrink again
        int row;
        for (row = 0; row < HALF_MAP; ++row) {
            this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;
            for (int column = 0; column < rowWidth; ++column, ++tileNumber) {
                tileGrid[rowFirstColumn + row * MC_MAP_XY_LIMIT + column] = tileNumber;
            }
            rowWidth += 2;
            rowFirstColumn--;
        }
        for (; row < MC_MAP_XY_LIMIT; ++row) {
            rowFirstColumn++;
            rowWidth -= 2;
            this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;
            for (int column = 0; column < rowWidth; ++column, ++tileNumber) {
                tileGrid[row * MC_MAP_XY_LIMIT + rowFirstColumn + column] = tileNumber;
            }
        }
        this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
        this->translationMatrix[row].firstTileOfRow = tileNumber;
        this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;

        for (int i = 0; i < 8; ++i) {
            this->screenPointToTileNumber[i] = 0;
        }
        int screenIndex = 8;

        // each orientation reads the grid in diagonal strips of 200 and 201 tiles in turn, from its own corner;
        // match-driven: the original sets the tile counter n before x, except in the strips of 201
        int startX;
        int startY;

        // orientation 0
        {
            int x;
            int y;
            int n;
            int r;
            for (r = HALF_MAP, startX = 0, startY = HALF_MAP - 1; r > 0; --r) {
                for (n = HALF_MAP, x = startX, y = startY; n > 0; ++x, --y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                for (x = startX, n = HALF_MAP, y = startY + 1; n >= 0; ++x, --y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                startX++;
                startY++;
            }
            for (n = HALF_MAP, x = startX, y = startY; n > 0; ++x, --y, --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
            }
        }

        // orientation 6
        {
            int x;
            int y;
            int n;
            int r;
            for (r = HALF_MAP, startX = HALF_MAP - 1, startY = MC_MAP_XY_LIMIT_MIN_1; r > 0; --r) {
                for (n = HALF_MAP, x = startX, y = startY; n > 0; --x, --y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                for (x = startX + 1, n = HALF_MAP, y = startY; n >= 0; --x, --y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                startX++;
                startY--;
            }
            for (n = HALF_MAP, x = startX, y = startY; n > 0; --x, --y, --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
            }
        }

        // orientation 4
        {
            int x;
            int y;
            int n;
            int r;
            for (r = HALF_MAP, startX = MC_MAP_XY_LIMIT_MIN_1, startY = HALF_MAP; r > 0; --r) {
                for (n = HALF_MAP, x = startX, y = startY; n > 0; --x, ++y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                for (x = startX, n = HALF_MAP, y = startY - 1; n >= 0; --x, ++y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                startX--;
                startY--;
            }
            for (n = HALF_MAP, x = startX, y = startY; n > 0; --x, ++y, --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
            }
        }

        // orientation 2
        {
            int x;
            int y;
            int n;
            int r;
            for (r = HALF_MAP, startX = HALF_MAP, startY = 0; r > 0; --r) {
                for (n = HALF_MAP, x = startX, y = startY; n > 0; ++x, ++y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                for (x = startX - 1, n = HALF_MAP, y = startY; n >= 0; ++x, ++y, --n) {
                    this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                }
                startX--;
                startY++;
            }
            for (n = HALF_MAP, x = startX, y = startY; n > 0; ++x, ++y, --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
            }
        }

        for (int y = 0; y < MC_MAP_XY_LIMIT; ++y) {
            for (int x = 0; x < MC_MAP_XY_LIMIT; ++x) {
                this->validTiles[y * MC_MAP_XY_LIMIT + x] = tileGrid[y * MC_MAP_XY_LIMIT + x] > 0;
            }
        }
    }

}
}
