#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427230
        // FUNCTION: STRONGHOLDCRUSADER 0x00427180
        void General::MainMenu_Unknown21_Prepare()
        {
            DAT_GameCore.isInGame = FALSE;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_combat3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat3_tgx_005a2134);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            int const top = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const left = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = left;
            menu->yPosition = top;
            DAT_MenuHandlerState.x = left;
            DAT_MenuHandlerState.y = top;
            DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_UNKNOWN_20, FALSE);
        }

    }
}
}
