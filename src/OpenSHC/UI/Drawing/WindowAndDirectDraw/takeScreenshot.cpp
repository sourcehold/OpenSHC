// disable deprecation warnings for strcpy, strcat and sprintf
#pragma warning(disable : 4996)

#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

#include <fstream>

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00479710
        // FUNCTION: STRONGHOLDCRUSADER 0x00479540
        void WindowAndDirectDraw::takeScreenshot(int screenshotNumber)
        {
            TCHAR path[1000];
            // NOTE: Requires direct, non-resolved call due to copy elision.
            _tcscpy(path, DAT_ResourceManager.paths_getDocumentsFolderString(true).c_str());
            if (screenshotNumber == -1) {
                // "screen_capture.bmp"
                _tcscat(path, TEXT(S_SCREEN_CAPTURE_BMP_005A6538));
            } else {
                TCHAR fileName[1000];
                // "screen_capture_%03d.bmp"
#ifdef UNICODE
                OpenSHC::Global::PrintToDestination(fileName,
                    TEXT(S_SCREEN_CAPTURE__03D_BMP_005A6520), screenshotNumber);
#else
                OpenSHC::OS::_sprintf(fileName, s_screen_capture__03d_bmp_005a6520, screenshotNumber);
#endif
                _tcscat(path, fileName);
            }

            // The game links its own copy of the VC8 library; this is the same std::ofstream from the compiler's
            // headers.
            std::ofstream file(path, std::ios::binary);
            if (file.fail()) {
                return;
            }

            this->bltMapGameSurfaceToScreenMenuSurfaceComplete();

            BITMAPFILEHEADER fileHeader;
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(fileHeader), 0, &fileHeader);
            DAT_LowLevelMemory.copyData(sizeof(fileHeader.bfType), (void*)DAT_BMP_MAGICVALUE, &fileHeader);
            fileHeader.bfSize
                = this->numPixel_GameX_x_3_x_GameY_0x4c + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
            fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
            // the bytes of both headers are named for the match: passed directly, the calls' registers change
            for (uint i = 0; i < sizeof(fileHeader); ++i) {
                int const value = ((byte*)&fileHeader)[i];
                file << (char)value;
            }

            BITMAPINFOHEADER infoHeader;
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(infoHeader), 0, &infoHeader);
            infoHeader.biSize = sizeof(infoHeader);
            infoHeader.biPlanes = 1;
            infoHeader.biBitCount = 24;
            infoHeader.biWidth = this->resolutionX;
            infoHeader.biHeight = this->resolutionY;
            infoHeader.biCompression = BI_RGB;
            infoHeader.biSizeImage = this->numPixel_GameX_x_3_x_GameY_0x4c;
            for (uint i = 0; i < sizeof(infoHeader); ++i) {
                int const value = ((byte*)&infoHeader)[i];
                file << (char)value;
            }

            // RGB565 rows, bottom-up, written as BGR24. The walking pointer and the named char locals are both needed
            // for the match (row[x] and the expressions passed directly each lose it).
            for (int y = this->resolutionY - 1; y >= 0; --y) {
                ushort* pixelPtr = this->surfacePointer_screenMenu + this->resolutionX * y;
                for (int x = 0; x < this->resolutionX; ++x) {
                    int const pixel = *pixelPtr++;
                    char const blue = (char)pixel << 3;
                    file << blue;
                    char const green = (char)(pixel >> 5) * 4;
                    file << green;
                    char const red = (char)((short)pixel >> 11) << 3;
                    file << red;
                }
            }
        }

    }
}
}
