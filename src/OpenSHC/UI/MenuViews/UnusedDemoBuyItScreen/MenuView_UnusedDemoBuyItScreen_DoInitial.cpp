#include "../UnusedDemoBuyItScreen.func.hpp"

#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x00426600
        void UnusedDemoBuyItScreen::MenuView_UnusedDemoBuyItScreen_DoInitial()
        {
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::PencilRenderCore_Func::drawColorBox, DAT_PencilRenderCore::ptr)(0,
                0, DAT_WindowAndDirectDraw::instance.resolutionX, DAT_WindowAndDirectDraw::instance.resolutionY,
                COL_BLACK::instance.shortValue);
            // the picture and the menu sit 24 pixels further right at 800x600
            int offset = 0;
            INT_00b960e0::instance = 0;
            if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                offset = 24;
                INT_00b960e0::instance = 24;
            }
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::drawGfxOnFlaggedSurface,
                DAT_TextureRenderCoreObject::ptr)(0,
                (DAT_WindowAndDirectDraw::instance.resolutionX
                    - DAT_TextureRenderCoreObject::instance.loadedGfxArray[0].width)
                        / 2
                    + offset,
                (DAT_WindowAndDirectDraw::instance.resolutionY
                    - DAT_TextureRenderCoreObject::instance.loadedGfxArray[0].height)
                    / 2);
            // Each arm sets the menu position itself, as in MenuView_BuildingAndStatusMenu_DoInitial: with one set of
            // stores behind the test the menu's y store comes out in front of the comparison instead of behind it.
            if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                int const y = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 24;
                Menu* const menu = DAT_MenuHandlerState::instance.currentMenu;
                menu->yPosition = y;
                menu->xPosition = x;
                DAT_MenuHandlerState::instance.x = x;
                DAT_MenuHandlerState::instance.y = y;
            } else {
                int const y = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState::instance.currentMenu;
                menu->yPosition = y;
                menu->xPosition = x;
                DAT_MenuHandlerState::instance.x = x;
                DAT_MenuHandlerState::instance.y = y;
            }
        }

    }
}
}
