#include "../UnusedOldTitleMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042DD30
        // FUNCTION: STRONGHOLDCRUSADER 0x0042DD00
        void UnusedOldTitleMenu::MenuView_UnusedOldTitleMenu_DoInitial()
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
            DAT_PencilRenderCore.drawPixelPattern4x4OverWholeScreen();
            int const top = (DAT_WindowAndDirectDraw.resolutionY - 400) / 2;
            int const left = (DAT_WindowAndDirectDraw.resolutionX - 600) / 2;
            DAT_PencilRenderCore.drawColorBox(left, top, left + 600, top + 400, COL_WHITE.shortValue);
            DAT_TextureRenderCoreObject.renderLoadedGfx(0, DAT_WindowAndDirectDraw.mainMenuBorderWidth + 100,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100);
            // "FireFly's"
            DAT_TextManagerObject.renderTextToScreen(s_FireFly_s_005a22c4,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 210,
                Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 15, FALSE, 0);
            // "Crusader"
            DAT_TextManagerObject.renderTextToScreen(s_Crusader_005a22b8,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 248,
                Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_000000, 17, FALSE, 0);
        }

    }
}
}
