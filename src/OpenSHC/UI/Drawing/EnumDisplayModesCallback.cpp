#include "../Drawing.func.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467DF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00467BC0
    HRESULT __stdcall Drawing::EnumDisplayModesCallback(DDSURFACEDESC* displayDesc, LPVOID userParam)
    {
        DWORD const width = displayDesc->dwWidth;
        DWORD const height = displayDesc->dwHeight;
        DWORD const bitCount = displayDesc->ddpfPixelFormat.dwRGBBitCount;
#ifdef OPENSHC_COMPATIBILITY
        // Not in the original: 32-bit modes count too, because initializeDirectDraw sets those on Windows 8 and later,
        // which offers no 16-bit modes.
        if (bitCount == 15 || bitCount == 16 || bitCount == 32) {
#else
        if (bitCount == 15 || bitCount == 16) {
#endif
            if (width == 800 && height == 600) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._800x600 = TRUE;
            } else if (width == 1024 && height == 768) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1024x768 = TRUE;
            } else if (width == 1024 && height == 600) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1024x600 = TRUE;
            } else if (width == 1280 && height == 1024) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1280x1024 = TRUE;
            } else if (width == 1600 && height == 1200) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1600x1200 = TRUE;
            } else if (width == 1280 && height == 720) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1280x720 = TRUE;
            } else if (width == 1440 && height == 900) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1440x900 = TRUE;
            } else if (width == 1920 && height == 1080) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1920x1080 = TRUE;
            } else if (width == 1920 && height == 1200) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1920x1200 = TRUE;
            } else if (width == 2560 && height == 1440) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._2560x1440 = TRUE;
            } else if (width == 2560 && height == 1600) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._2560x1600 = TRUE;
            } else if (width == 1366 && height == 768) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1366x768 = TRUE;
            } else if (width == 1360 && height == 768) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1360x768 = TRUE;
            } else if (width == 1680 && height == 1050) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1680x1050 = TRUE;
            } else if (width == 1600 && height == 900) {
                DAT_WindowAndDirectDraw.resolutionSupported_0x68.fields._1600x900 = TRUE;
            }
        }
        return DDENUMRET_OK;
    }

}
}
