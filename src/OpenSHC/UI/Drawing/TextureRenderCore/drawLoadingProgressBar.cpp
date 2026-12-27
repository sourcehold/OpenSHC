#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/COL_DARK_RED.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/TIME_LastVisualLoadingBarUpdate.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CA80
        // FUNCTION: STRONGHOLDCRUSADER 0x0044C850
        void TextureRenderCore::drawLoadingProgressBar(GmID currentGmId, int barLengthUnk)
        {
            DWORD const now = timeGetTime();
            if ((int)(now - TIME_LastVisualLoadingBarUpdate) <= 30) {
                return;
            }
            TIME_LastVisualLoadingBarUpdate = now;
            DAT_PencilRenderCore.drawColorBox(DAT_MenuHandlerState.x + 236, DAT_MenuHandlerState.y + 571,
                currentGmId * 328 / barLengthUnk + 236 + DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 579,
                COL_DARK_RED.shortValue);
            DAT_WindowAndDirectDraw.bltScreenMenuSurfaceToScreen(DAT_MenuHandlerState.x + 235,
                DAT_MenuHandlerState.y + 570, DAT_MenuHandlerState.x + 565, DAT_MenuHandlerState.y + 580);
        }

    }
}
}
