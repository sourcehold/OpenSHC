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
        int tileGrid[MC_MAP_XY_LIMIT * MC_MAP_XY_LIMIT];
        for (int i = 0; i < countof(tileGrid); i++) {
            tileGrid[i] = 0;
        }

        // the map is a diamond: rows grow by two tiles down to the middle, then shrink again
        int rowFirstColumn = HALF_MAP - 1;
        int rowWidth = 2;
        int rowSpan = MC_MAP_XY_LIMIT - 2;
        int row = 0;
        for (; row < HALF_MAP; row++) {
            this->translationMatrix[row].distanceToCenter = rowSpan / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - rowSpan / 2;
            int x = rowFirstColumn;
            for (int column = 0; column < rowWidth; column++) {
                tileGrid[row * MC_MAP_XY_LIMIT + x] = tileNumber;
                x++;
                tileNumber++;
            }
            rowSpan -= 2;
            rowFirstColumn--;
            rowWidth += 2;
        }
        rowSpan = MC_MAP_XY_LIMIT - rowWidth;
        for (; row < MC_MAP_XY_LIMIT; row++) {
            rowFirstColumn++;
            rowSpan += 2;
            rowWidth -= 2;
            this->translationMatrix[row].distanceToCenter = rowSpan / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - rowSpan / 2;
            int x = rowFirstColumn;
            for (int column = 0; column < rowWidth; column++) {
                tileGrid[row * MC_MAP_XY_LIMIT + x] = tileNumber;
                x++;
                tileNumber++;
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
                x++;
                y--;
            }
            x = startX;
            y = startY + 1;
            for (int n = HALF_MAP; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x++;
                y--;
            }
            startX++;
            startY++;
        }
        {
            int y = startY;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + startX];
                startX++;
                y--;
            }
        }

        // orientation 6
        startX = HALF_MAP - 1;
        startY = MC_MAP_XY_LIMIT_MIN_1;
        for (int r = 0; r < HALF_MAP; r++) {
            int x = startX;
            int y = startY;
            for (int n = 0; n < HALF_MAP; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x--;
                y--;
            }
            startX++;
            x = startX;
            y = startY;
            for (int n = HALF_MAP; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x--;
                y--;
            }
            startY--;
        }
        {
            int y = startY;
            for (int n = 0; n < HALF_MAP; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + startX];
                startX--;
                y--;
            }
        }

        // orientation 4
        startX = HALF_MAP - 1;
        startY = HALF_MAP;
        for (; startY > 0; startX--, startY--) {
            int y = startY;
            for (int i = HALF_MAP; i > 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * MC_MAP_XY_LIMIT + i];
                y++;
            }
            y = startY - 1;
            for (int i = HALF_MAP; i >= 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * MC_MAP_XY_LIMIT + i];
                y++;
            }
        }
        {
            int y = startY;
            for (int i = HALF_MAP; i > 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * MC_MAP_XY_LIMIT + i];
                y++;
            }
        }

        // orientation 2
        startX = HALF_MAP;
        startY = 0;
        for (; startX > 0; startX--, startY++) {
            int x = startX;
            int y = startY;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x++;
                y++;
            }
            x = startX - 1;
            y = startY;
            for (int n = HALF_MAP; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + x];
                x++;
                y++;
            }
        }
        {
            int y = startY;
            for (int n = HALF_MAP; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * MC_MAP_XY_LIMIT + startX];
                startX++;
                y++;
            }
        }

        for (int y = 0; y < MC_MAP_XY_LIMIT; y++) {
            for (int x = 0; x < MC_MAP_XY_LIMIT; x++) {
                this->DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] = tileGrid[y * MC_MAP_XY_LIMIT + x] > 0;
            }
        }
    }

}
}
