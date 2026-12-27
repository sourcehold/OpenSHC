#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/Rendering/ColorMode.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#ifdef OPENSHC_COMPATIBILITY
        // Not in the original: asks DirectDraw for an RGB565 surface instead of one in the display's format.
        static void requestRGB565(DDSURFACEDESC* desc)
        {
            desc->dwFlags |= DDSD_PIXELFORMAT;
            desc->ddpfPixelFormat.dwSize = sizeof(desc->ddpfPixelFormat);
            desc->ddpfPixelFormat.dwFlags = DDPF_RGB;
            desc->ddpfPixelFormat.dwRGBBitCount = 16;
            desc->ddpfPixelFormat.dwRBitMask = 0xF800;
            desc->ddpfPixelFormat.dwGBitMask = 0x07E0;
            desc->ddpfPixelFormat.dwBBitMask = 0x001F;
        }
#endif

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046FC90
        // FUNCTION: STRONGHOLDCRUSADER 0x0046FA70
        BOOLEnum WindowAndDirectDraw::initializeDirectDraw()
        {
#ifdef OPENSHC_COMPATIBILITY
            // Not in the original: Windows 8 and later (TestOSVersion) refuse 16-bit display modes unless the
            // compatibility database applies its DWM8And16Bit shim, and asking for one is what makes the Program
            // Compatibility Assistant apply it for good, which on a multi-monitor setup can show the game on another
            // monitor than the one with its window and cursor. So there the display runs at 32 bits from the start:
            // the game keeps drawing into RGB565 offscreen surfaces, and DirectDraw converts them when they are blitted
            // to the backbuffer. Only the default driver converts; the emulation-only DirectDraw the original creates
            // there fails those blits with DDERR_UNSUPPORTED.
            BOOL const displayIs32Bit = OpenSHC::Global::TestOSVersion();
            if (this->pointerToIDirectDrawInterface == NULL) {
                if (DirectDrawCreate(NULL, &this->pointerToIDirectDrawInterface, NULL) != DD_OK) {
                    return FALSE;
                }
                this->NOTSelfBufferOrWindowMode_0xf8 = TRUE;
            }
#else
            if (this->pointerToIDirectDrawInterface == NULL) {
                // Both creates are checked: the emulation-only branch jumps to the same result test.
                HRESULT result;
                if (OpenSHC::Global::TestOSVersion()) {
                    result
                        = DirectDrawCreate((GUID*)DDCREATE_EMULATIONONLY, &this->pointerToIDirectDrawInterface, NULL);
                    this->NOTSelfBufferOrWindowMode_0xf8 = TRUE;
                } else {
                    result = DirectDrawCreate(NULL, &this->pointerToIDirectDrawInterface, NULL);
                    this->NOTSelfBufferOrWindowMode_0xf8 = TRUE;
                }
                if (result != DD_OK) {
                    return FALSE;
                }
            }
#endif

            DDCAPS caps;
            OpenSHC::OS::_memset(&caps, 0, sizeof(caps));
            caps.dwSize = sizeof(caps);
            this->pointerToIDirectDrawInterface->GetCaps(&caps, NULL);
            if ((caps.dwCaps2 & DDCAPS2_CANBOBHARDWARE) == 0) {
                this->not_DDCAPS2_CANBOBHARDWARE_0xe0 = TRUE;
            }

            this->pointerToIDirectDrawInterface->EnumDisplayModes(
                0, NULL, NULL, OpenSHC::UI::Drawing::EnumDisplayModesCallback);

            if (this->currentGameResolution < 0
                || this->resolutionSupported_0x68.array[this->currentGameResolution] == 0) {
                this->currentGameResolution = OpenSHC::Rendering::SRE_neg1;
                for (int resolution = OpenSHC::Rendering::SRE_1920x1200; resolution > 0; --resolution) {
                    if (this->resolutionSupported_0x68.array[resolution] != 0) {
                        this->currentGameResolution = resolution;
                        break;
                    }
                }
                if (this->currentGameResolution == OpenSHC::Rendering::SRE_neg1) {
                    if (this->resolutionSupported_0x68.array[OpenSHC::Rendering::SRE_1360x768] != 0) {
                        this->currentGameResolution = OpenSHC::Rendering::SRE_1360x768;
                    } else if (this->resolutionSupported_0x68.array[OpenSHC::Rendering::SRE_1024x600] != 0) {
                        this->currentGameResolution = OpenSHC::Rendering::SRE_1024x600;
                    } else {
                        this->currentGameResolution = OpenSHC::Rendering::SRE_800x600;
                    }
                }
                this->setupPreferredScreenResolution();
            }

            if (this->runGameAsExclusiveFullscreen) {
                if (this->pointerToIDirectDrawInterface->SetCooperativeLevel(
                        this->windowHandle, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWREBOOT)
                        != DD_OK
#ifdef OPENSHC_COMPATIBILITY
                    || this->pointerToIDirectDrawInterface->SetDisplayMode(
                           this->resolutionX, this->resolutionY, displayIs32Bit ? 32 : 16)
                        != DD_OK) {
#else
                    || this->pointerToIDirectDrawInterface->SetDisplayMode(this->resolutionX, this->resolutionY, 16)
                        != DD_OK) {
#endif
                    this->releaseSurfacesAndDirectDraw(TRUE);
                    return FALSE;
                }
            } else if (this->pointerToIDirectDrawInterface->SetCooperativeLevel(this->windowHandle, DDSCL_NORMAL)
                != DD_OK) {
                this->releaseSurfacesAndDirectDraw(TRUE);
                return FALSE;
            }

            DDSURFACEDESC desc;
            if (!this->NOTSelfBufferOrWindowMode_0xf8) {
                OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
                desc.dwSize = sizeof(desc);
                desc.dwFlags = DDSD_CAPS;
                desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
                if (this->pointerToIDirectDrawInterface->CreateSurface(
                        &desc, &this->directDrawBackbufferSurfacePointer, NULL)
                    != DD_OK) {
                    this->releaseSurfacesAndDirectDraw(TRUE);
                    return FALSE;
                }
            } else {
                OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
                desc.dwBackBufferCount = 1;
                desc.dwSize = sizeof(desc);
                desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
                desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
                if (this->pointerToIDirectDrawInterface->CreateSurface(
                        &desc, &this->directDrawPrimarySurfacePointer, NULL)
                    != DD_OK) {
                    this->releaseSurfacesAndDirectDraw(TRUE);
                    return FALSE;
                }
                OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
                desc.dwSize = sizeof(desc);
                desc.dwFlags = DDSD_CAPS;
                desc.ddsCaps.dwCaps = DDSCAPS_BACKBUFFER;
                if (this->directDrawPrimarySurfacePointer->GetAttachedSurface(
                        &desc.ddsCaps, &this->directDrawBackbufferSurfacePointer)
                    != DD_OK) {
                    this->releaseSurfacesAndDirectDraw(TRUE);
                    return FALSE;
                }
            }

            OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
            desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
            desc.dwHeight = this->resolutionY;
            desc.dwWidth = this->resolutionX;
#ifdef OPENSHC_COMPATIBILITY
            if (displayIs32Bit) {
                requestRGB565(&desc);
            }
#endif
            if (this->pointerToIDirectDrawInterface->CreateSurface(
                    &desc, &this->directDrawOffscreenSurfacePointer_screenMenu, NULL)
                != DD_OK) {
                this->releaseSurfacesAndDirectDraw(TRUE);
                return FALSE;
            }
            DAT_BinkControlState.screenMenuSurfaceType_0x5c
                = BinkDDSurfaceType(this->directDrawOffscreenSurfacePointer_screenMenu);
            this->surfDescBink_offSurfScreenMenu_0x104 = desc;
            if (this->directDrawOffscreenSurfacePointer_screenMenu->Lock(NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK) {
                this->releaseSurfacesAndDirectDraw(TRUE);
                return FALSE;
            }
            this->surfacePointer_screenMenu = (ushort*)desc.lpSurface;
            this->directDrawOffscreenSurfacePointer_screenMenu->Unlock(NULL);

            OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
            desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
            // size of the map rendering surface
            desc.dwHeight = 2076;
            desc.dwWidth = 4056;
#ifdef OPENSHC_COMPATIBILITY
            if (displayIs32Bit) {
                requestRGB565(&desc);
            }
#endif
            // The original keeps this field's address in a register for both uses below.
            LPDIRECTDRAWSURFACE* const mapGameSurface = &this->directDrawOffscreenSurfacePointer_mapGame;
            if (this->pointerToIDirectDrawInterface->CreateSurface(&desc, mapGameSurface, NULL) != DD_OK) {
                this->releaseSurfacesAndDirectDraw(TRUE);
                return FALSE;
            }
            DAT_BinkControlState.mapGameSurfaceType = BinkDDSurfaceType(*mapGameSurface);
            this->surfDescBink_offSurfMapGame = desc;
            if (this->directDrawOffscreenSurfacePointer_mapGame->Lock(NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK) {
                this->releaseSurfacesAndDirectDraw(TRUE);
                return FALSE;
            }
            this->surfacePointer_mapGame = (ushort*)desc.lpSurface;
            this->directDrawOffscreenSurfacePointer_mapGame->Unlock(NULL);

            OpenSHC::OS::_memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            desc.ddpfPixelFormat.dwSize = sizeof(desc.ddpfPixelFormat);
            desc.dwFlags = DDSD_PIXELFORMAT;
#ifdef OPENSHC_COMPATIBILITY
            // Not in the original, which reads the backbuffer: the screen surface the game draws into has the same
            // format as the backbuffer on a 16-bit display, and stays RGB565 on a 32-bit one.
            this->directDrawOffscreenSurfacePointer_screenMenu->GetSurfaceDesc(&desc);
#else
            this->directDrawBackbufferSurfacePointer->GetSurfaceDesc(&desc);
#endif
            this->colorBitMode = OpenSHC::Rendering::RGB_555;
            // a 6-bit green mask means RGB565
            if (desc.ddpfPixelFormat.dwGBitMask == 2016) {
                this->colorBitMode = OpenSHC::Rendering::RGB_565;
            }
            OpenSHC::UI::Drawing::InitializeColors();

            // The original reads these two fields through the global instance, not through this.
            if (DAT_WindowAndDirectDraw.runGameAsExclusiveFullscreen) {
                SetRect(&DAT_WindowAndDirectDraw.clientOnScreenCoords, 0, 0, GetSystemMetrics(SM_CXSCREEN),
                    GetSystemMetrics(SM_CYSCREEN));
                return TRUE;
            }
            GetClientRect(this->windowHandle, &DAT_WindowAndDirectDraw.clientOnScreenCoords);
            ClientToScreen(this->windowHandle, (LPPOINT)&DAT_WindowAndDirectDraw.clientOnScreenCoords.left);
            ClientToScreen(this->windowHandle, (LPPOINT)&DAT_WindowAndDirectDraw.clientOnScreenCoords.right);
            UpdateWindow(this->windowHandle);
            return TRUE;
        }

    }
}
}
