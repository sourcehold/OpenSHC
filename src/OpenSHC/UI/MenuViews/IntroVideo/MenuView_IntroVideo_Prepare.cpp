#include "../IntroVideo.func.hpp"

#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/TIME_IntroVideo_Prepare.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424A60
        // FUNCTION: STRONGHOLDCRUSADER 0x00424A50
        void IntroVideo::MenuView_IntroVideo_Prepare()
        {
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            // "intro.bik"
#ifdef OPENSHC_EXTREME
            DAT_BinkControlState.playBINK(
                0, S_SHCX_INTRO3_BIK_005A1F80, 0, 0, DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 0);
#else
            DAT_BinkControlState.playBINK(
                0, s_intro_bik_005a1f80, 0, 0, DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 0);
#endif
            TIME_IntroVideo_Prepare = timeGetTime();
        }

    }
}
}
