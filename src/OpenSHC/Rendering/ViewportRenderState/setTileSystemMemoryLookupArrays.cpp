#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADER 0x004E2050
    void ViewportRenderState::setTileSystemMemoryLookupArrays()
    {
        int tileNumber = 0;
        int tileGrid[160000];
        for (int i = 0; i < 160000; i++) {
            tileGrid[i] = 0;
        }

        // the map is a diamond: rows grow by two tiles down to the middle, then shrink again
        int rowFirstColumn = 199;
        int rowWidth = 2;
        int rowSpan = 398;
        int row;
        for (row = 0; row < 200; row++) {
            this->translationMatrix[row].distanceToCenter = rowSpan / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - rowSpan / 2;
            int x = rowFirstColumn;
            for (int column = 0; column < rowWidth; column++) {
                tileGrid[row * 400 + x] = tileNumber;
                x++;
                tileNumber++;
            }
            rowSpan -= 2;
            rowFirstColumn--;
            rowWidth += 2;
        }
        rowSpan = 400 - rowWidth;
        for (; row < 400; row++) {
            rowFirstColumn++;
            rowSpan += 2;
            rowWidth -= 2;
            this->translationMatrix[row].distanceToCenter = rowSpan / 2;
            this->translationMatrix[row].firstTileOfRow = tileNumber;
            this->translationMatrix[row].addXgetTile = tileNumber - rowSpan / 2;
            int x = rowFirstColumn;
            for (int column = 0; column < rowWidth; column++) {
                tileGrid[row * 400 + x] = tileNumber;
                x++;
                tileNumber++;
            }
        }
        this->translationMatrix[row].distanceToCenter = (400 - rowWidth) / 2;
        this->translationMatrix[row].firstTileOfRow = tileNumber;
        this->translationMatrix[row].addXgetTile = tileNumber - (400 - rowWidth) / 2;

        for (int i = 0; i < 8; i++) {
            this->screenPointToTileNumber[i] = 0;
        }
        int screenIndex = 8;

        // orientation 0
        int startX = 0;
        int startY = 199;
        for (int r = 200; r > 0; r--) {
            int x = startX;
            int y = startY;
            for (int n = 200; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x++;
                y--;
            }
            x = startX;
            y = startY + 1;
            for (int n = 200; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x++;
                y--;
            }
            startX++;
            startY++;
        }
        {
            int y = startY;
            for (int n = 200; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + startX];
                startX++;
                y--;
            }
        }

        // orientation 6
        startX = 199;
        startY = 399;
        for (int r = 0; r < 200; r++) {
            int x = startX;
            int y = startY;
            for (int n = 0; n < 200; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x--;
                y--;
            }
            startX++;
            x = startX;
            y = startY;
            for (int n = 200; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x--;
                y--;
            }
            startY--;
        }
        {
            int y = startY;
            for (int n = 0; n < 200; n++) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + startX];
                startX--;
                y--;
            }
        }

        // orientation 4
        startX = 199;
        startY = 200;
        while (startY > 0) {
            int y = startY;
            for (int i = 200; i > 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * 400 + i];
                y++;
            }
            y = startY - 1;
            for (int i = 200; i >= 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * 400 + i];
                y++;
            }
            startX--;
            startY--;
        }
        {
            int y = startY;
            for (int i = 200; i > 0; i--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[startX + y * 400 + i];
                y++;
            }
        }

        // orientation 2
        startX = 200;
        startY = 0;
        do {
            int x = startX;
            int y = startY;
            for (int n = 200; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x++;
                y++;
            }
            x = startX - 1;
            y = startY;
            for (int n = 200; n >= 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + x];
                x++;
                y++;
            }
            startX--;
            startY++;
        } while (startX > 0);
        {
            int y = startY;
            for (int n = 200; n > 0; n--) {
                this->screenPointToTileNumber[screenIndex++] = tileGrid[y * 400 + startX];
                startX++;
                y++;
            }
        }

        for (int y = 0; y < 400; y++) {
            for (int x = 0; x < 400; x++) {
                this->DAT_BinaryTileMap400x400[y * 400 + x] = tileGrid[y * 400 + x] > 0;
            }
        }
    }

}
}
