#include "../Unknown61ReturnToSkrimishMenuUnk.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427340
        // FUNCTION: STRONGHOLDCRUSADER 0x004272C0
        void Unknown61ReturnToSkrimishMenuUnk::MenuView_ReturnToSkirmishSetup_DoEveryFrame()
        {
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->yPosition = borderHeight;
            menu->xPosition = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
        }

    }
}
}
