#include "../MainMenu.func.hpp"

#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_MainMenuSwingSwordBool.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424CE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424CD0
        void MainMenu::MenuView_MainMenu_DoInitial()
        {
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            OpenSHC::UI::MenuViews::General::DrawOuterMenuBorder();
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_UnknownGFXIndex,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].height)
                    / 2);
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            INT_00b95f68 = FALSE;
            // "richard_swordswing.bik"
            DAT_BinkControlState.playBINK(0, s_richard_swordswing_bik_005a1fc4, 0, 0,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 508, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 22,
                0);
            DAT_MainMenuSwingSwordBool = 0;
        }

    }
}
}
