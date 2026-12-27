#include "../Credits.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_00ed2784.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB340
    // FUNCTION: STRONGHOLDCRUSADER 0x004DAFB0
    void Credits::RenderTextPageProgressBar()
    {
        DWORD elapsed = timeGetTime() - DAT_ARRAY_00ed26d0[0].x;
        if (elapsed > 1000000) {
            elapsed = 0;
        }
        DAT_00ed2784 = elapsed / 80;
        if (DAT_00ed2784 > 580) {
            DAT_00ed2784 = 580;
        }
        RECT sourceRect;
        sourceRect.left = 0;
        sourceRect.right = 540;
        sourceRect.top = DAT_00ed2784;
        sourceRect.bottom = DAT_00ed2784 + 220;
        RECT destinationRect;
        destinationRect.left = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 20;
        destinationRect.top = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 20;
        destinationRect.right = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 560;
        destinationRect.bottom = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 240;
        DAT_WindowAndDirectDraw.bltMapGameSurfaceToScreenMenuSurface(sourceRect, destinationRect);
        // fade the top and bottom edges of the page
        for (int i = 0; i < 30; ++i) {
            DAT_PencilRenderCore.drawBlendedBlackBox(destinationRect.left, destinationRect.top + i * 2,
                destinationRect.left + 539, destinationRect.top + i * 2 + 1, i + 2);
        }
        for (int i = 0; i < 30; ++i) {
            int const y = destinationRect.top + 220 - i * 2;
            DAT_PencilRenderCore.drawBlendedBlackBox(destinationRect.left, y, destinationRect.left + 539, y + 1, i + 2);
        }
    }

}
}
