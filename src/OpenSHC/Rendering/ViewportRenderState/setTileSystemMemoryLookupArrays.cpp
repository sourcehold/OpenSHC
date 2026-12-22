#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

namespace OpenSHC {
namespace Rendering {

    using namespace OpenSHC::Map;

    // half the map width, the widest rows of the diamond
    enum { HALF_MAP = MC_MAP_XY_LIMIT / 2 };

    // FUNCTION: STRONGHOLDCRUSADER 0x004E2050
    void ViewportRenderState::setTileSystemMemoryLookupArrays()
    {
        int tileNumber = 0;
        int rowWidth = 2;
        int tileGrid[MC_MAP_XY_LIMIT * MC_MAP_XY_LIMIT];
        for (int i = 0; i < countof(tileGrid); i++) {
            tileGrid[i] = 0;
        }

        // the map is a diamond: rows grow by two tiles down to the middle, then shrink again
        int rowFirstColumn = HALF_MAP - 1;
        int row;
        for (row = 0; row < HALF_MAP; row++) {
            this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;
            for (int column = 0; column < rowWidth; column++, tileNumber++) {
                tileGrid[rowFirstColumn + row * MC_MAP_XY_LIMIT + column] = tileNumber;
            }
            rowWidth += 2;
            rowFirstColumn--;
        }
        for (; row < MC_MAP_XY_LIMIT; row++) {
            rowFirstColumn++;
            rowWidth -= 2;
            this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;
            for (int column = 0; column < rowWidth; column++, tileNumber++) {
                tileGrid[row * MC_MAP_XY_LIMIT + rowFirstColumn + column] = tileNumber;
            }
        }
        this->translationMatrix[row].distanceToCenter = (MC_MAP_XY_LIMIT - rowWidth) / 2;
        this->translationMatrix[row].firstTileOfRow = tileNumber;
        this->translationMatrix[row].addXgetTile = tileNumber - (MC_MAP_XY_LIMIT - rowWidth) / 2;

        for (int i = 0; i < 8; i++) {
            this->screenPointToTileNumber[i] = 0;
        }
        int screenIndex = 8;

        // orientation 0
        int startX = 0;
        int startY = HALF_MAP - 1;
        for (int r = HALF_MAP; r > 0; r--) {
            int x = startX;
            int y = startY;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                y--;
                x++;
            }
            x = startX;
            y = startY + 1;
            for (int n = HALF_MAP; n >= 0; --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                y--;
                x++;
            }
            startX++;
            startY++;
        }
        {
            int x = startX;
            int y = MC_MAP_XY_LIMIT_MIN_1;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x++;
                y--;
            }
        }

        // orientation 6
        startX = HALF_MAP - 1;
        startY = MC_MAP_XY_LIMIT_MIN_1;
        for (int r = 0; r < HALF_MAP; r++) {
            int x = startX;
            int y = startY * MC_MAP_XY_LIMIT;
            for (int n = 0; n < HALF_MAP; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + x];
                x--;
                y -= MC_MAP_XY_LIMIT;
            }
            int nextStartX = startX + 1;
            // x starts from startX + 1 spelled out (not from nextStartX): the compiler then counts this loop
            // with x - startX + 199, as the original does; the row uses the same difference
            x = startX + 1;
            y = (x - startX + startY) * MC_MAP_XY_LIMIT - MC_MAP_XY_LIMIT;
            for (int n = HALF_MAP; n >= 0; n--, x--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + x];
                y -= MC_MAP_XY_LIMIT;
            }
            startX = nextStartX;
            startY--;
        }
        {
            int x = startX;
            int y = startY * MC_MAP_XY_LIMIT;
            for (int n = 0; n < HALF_MAP; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + x];
                x--;
                y -= MC_MAP_XY_LIMIT;
            }
        }

        // orientation 4
        int column = HALF_MAP - 1;
        int rowBase;
        for (rowBase = HALF_MAP * MC_MAP_XY_LIMIT; rowBase > 0; rowBase -= MC_MAP_XY_LIMIT) {
            int y = rowBase;
            for (int dx = HALF_MAP; dx > 0; dx--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[column + y + dx];
                y += MC_MAP_XY_LIMIT;
            }
            y = rowBase - MC_MAP_XY_LIMIT;
            for (int dx = HALF_MAP; dx >= 0; dx--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[column + y + dx];
                y += MC_MAP_XY_LIMIT;
            }
            column--;
        }
        // the last strip: rowBase is 0 and column -1 here
        {
            int y = 0;
            int lastColumn = -1;
            for (int dx = HALF_MAP; dx > 0; dx--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[lastColumn + y + dx];
                y += MC_MAP_XY_LIMIT;
            }
        }

        // orientation 2
        int startColumn = HALF_MAP;
        int rowY = 0;
        do {
            int x = startColumn;
            int y = rowY * MC_MAP_XY_LIMIT;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + x];
                x++;
                y += MC_MAP_XY_LIMIT;
            }
            int const nextStartColumn = startColumn - 1;
            x = nextStartColumn;
            y = (nextStartColumn - startColumn + 1 + rowY) * MC_MAP_XY_LIMIT;
            for (int n = HALF_MAP; n >= 0; --n) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + x];
                x++;
                y += MC_MAP_XY_LIMIT;
            }
            startColumn = nextStartColumn;
            rowY++;
        } while (startColumn > 0);
        {
            int y = rowY * MC_MAP_XY_LIMIT;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y + startColumn];
                startColumn++;
                y += MC_MAP_XY_LIMIT;
            }
        }

        for (int y = 0; y < MC_MAP_XY_LIMIT; y++) {
            for (int x = 0; x < MC_MAP_XY_LIMIT; x++) {
                this->validTiles[y * MC_MAP_XY_LIMIT + x] = tileGrid[y * MC_MAP_XY_LIMIT + x] > 0;
            }
        }
    }

}
}
