#include "../UnusedDemoBuyItScreen.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b960e0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004266B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00426600
        void UnusedDemoBuyItScreen::MenuView_UnusedDemoBuyItScreen_DoInitial()
        {
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            // the picture and the menu sit 24 pixels further right at 800x600
            int offset = 0;
            INT_00b960e0 = 0;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                offset = 24;
                INT_00b960e0 = 24;
            }
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2
                    + offset,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            // each arm sets the menu position itself, as in the original (and MenuView_BuildingAndStatusMenu_DoInitial)
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 24;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->yPosition = y;
                menu->xPosition = x;
                DAT_MenuHandlerState.x = x;
                DAT_MenuHandlerState.y = y;
            } else {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->yPosition = y;
                menu->xPosition = x;
                DAT_MenuHandlerState.x = x;
                DAT_MenuHandlerState.y = y;
            }
        }

    }
}
}
