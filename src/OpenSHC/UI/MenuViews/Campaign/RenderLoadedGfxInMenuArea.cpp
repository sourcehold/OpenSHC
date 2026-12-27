#include "../Campaign.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA900
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA570
        void Campaign::RenderLoadedGfxInMenuArea(int loadedGfxIndex, int xPosInMenuRect, int yPosInMenuRect)
        {
            int const width = DAT_TextureRenderCoreObject.loadedGfxArray[loadedGfxIndex].width;
            int const height = DAT_TextureRenderCoreObject.loadedGfxArray[loadedGfxIndex].height;
            int const maxX = DAT_WindowAndDirectDraw.resolutionX - DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            int const maxY = DAT_WindowAndDirectDraw.resolutionY - DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const xPos = xPosInMenuRect + DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            int const yPos = yPosInMenuRect + DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            if (width == 1024 && height == 768) {
                // a full-screen picture is centred on the screen
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(loadedGfxIndex,
                    (DAT_WindowAndDirectDraw.resolutionX - 1024) >> 1,
                    (DAT_WindowAndDirectDraw.resolutionY - 768) >> 1);
                return;
            }
            if (xPos >= DAT_WindowAndDirectDraw.mainMenuBorderWidth && width + xPos <= maxX
                && yPos >= DAT_WindowAndDirectDraw.mainMenuBorderHeight && height + yPos <= maxY) {
                DAT_TextureRenderCoreObject.renderLoadedGfx(loadedGfxIndex, xPos, yPos);
                return;
            }
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(loadedGfxIndex, xPos, yPos);
        }

    }
}
}
