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

namespace OpenSHC {
namespace UI {
    namespace Rendering {

        // FUNCTION: STRONGHOLDCRUSADER 0x00479540
        void WindowAndDirectDraw::takeScreenshot(int screenshotNumber)
        {
            char path[1000];
            // NOTE: Requires direct, non-resolved call due to copy elision.
            strcpy(path, DAT_ResourceManager::ptr->paths_getDocumentsFolderString(true).c_str());
            if (screenshotNumber == -1) {
                // "screen_capture.bmp"
                strcat(path, S_SCREEN_CAPTURE_BMP_005A6538);
            } else {
                char fileName[1000];
                // "screen_capture_%03d.bmp"
                MACRO_CALL(OpenSHC::OS_Func::_sprintf)(fileName, s_screen_capture__03d_bmp_005a6520, screenshotNumber);
                strcat(path, fileName);
            }

            // The game links its own copy of the VC8 library; this is the same std::ofstream from the compiler's
            // headers.
            std::ofstream file(path, std::ios::binary);
            if (file.fail()) {
                return;
            }

            MACRO_CALL_MEMBER(
                OpenSHC::UI::Rendering::WindowAndDirectDraw_Func::bltMapGameSurfaceToScreenMenuSurfaceComplete, this)();

            BITMAPFILEHEADER fileHeader;
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                sizeof(fileHeader), 0, &fileHeader);
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
                sizeof(fileHeader.bfType), (void*)DAT_BMP_MAGICVALUE, &fileHeader);
            fileHeader.bfSize
                = this->numPixel_GameX_x_3_x_GameY_0x4c + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
            fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
            for (uint i = 0; i < sizeof(fileHeader); ++i) {
                file << ((char*)&fileHeader)[i];
            }

            BITMAPINFOHEADER infoHeader;
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                sizeof(infoHeader), 0, &infoHeader);
            infoHeader.biSize = sizeof(infoHeader);
            infoHeader.biPlanes = 1;
            infoHeader.biBitCount = 24;
            infoHeader.biWidth = this->resolutionX;
            infoHeader.biHeight = this->resolutionY;
            infoHeader.biCompression = BI_RGB;
            infoHeader.biSizeImage = this->numPixel_GameX_x_3_x_GameY_0x4c;
            for (uint i = 0; i < sizeof(infoHeader); ++i) {
                file << ((char*)&infoHeader)[i];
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
