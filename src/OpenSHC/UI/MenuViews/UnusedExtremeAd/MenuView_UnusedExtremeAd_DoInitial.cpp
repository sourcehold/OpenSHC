#include "../UnusedExtremeAd.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E1DE0
        // FUNCTION: STRONGHOLDCRUSADER 0x004E1A50
        void UnusedExtremeAd::MenuView_UnusedExtremeAd_DoInitial()
        {
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            OpenSHC::UI::Credits::RenderActiveCreditsElements();
        }

    }
}
}
