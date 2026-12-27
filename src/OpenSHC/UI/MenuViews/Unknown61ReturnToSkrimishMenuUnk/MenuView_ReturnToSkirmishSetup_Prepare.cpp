#include "../Unknown61ReturnToSkrimishMenuUnk.func.hpp"

#include "OpenSHC/Game/Skirmish/SkirmishLobbySetupStructure.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/SelectCrusade.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440B80
        // FUNCTION: STRONGHOLDCRUSADER 0x004409C0
        void Unknown61ReturnToSkrimishMenuUnk::MenuView_ReturnToSkirmishSetup_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_combat3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat3_tgx_005a2134);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            OpenSHC::UI::MenuViews::General::DrawOuterMenuBorder();
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            // 2 is the Custom Game button
            UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(2);
            SEC_SkirmishLobbySetupStructure.restoreSkirmishLobbySetup();
        }

    }
}
}
