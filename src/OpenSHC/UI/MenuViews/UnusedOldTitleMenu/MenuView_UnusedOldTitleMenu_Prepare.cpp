#include "../UnusedOldTitleMenu.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042DCE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042DCB0
        void UnusedOldTitleMenu::MenuView_UnusedOldTitleMenu_Prepare()
        {
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            DAT_GameCore.isInGame = FALSE;
            menu->yPosition = borderHeight;
            menu->xPosition = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "gm_fly.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_gm_fly_tgx_005a2110);
        }

    }
}
}
