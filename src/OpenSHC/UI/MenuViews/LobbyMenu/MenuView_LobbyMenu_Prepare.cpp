#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95f6c.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"
#include "OpenSHC/Globals/INT_00b960fc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004273A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00427320
        void LobbyMenu::MenuView_LobbyMenu_Prepare()
        {
            DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
            DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
            DAT_GameCore.currentTrailType = Game::TT_FIRST_EDITION;
            DAT_GameCore.isInGame = FALSE;
            DAT_GameSynchronyState.field_0x106ee4 = 0;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_combat3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat3_tgx_005a2134);
            // "firefly-small.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_firefly_small_tgx_005a226c);
            // "table.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_table_tgx_005a2260);
            // "tslice1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice1_tgx_005a2254);
            // "tslice2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice2_tgx_005a2248);
            // "tslice3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice3_tgx_005a223c);
            // "tslice4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice4_tgx_005a2230);
            // "tslice5.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice5_tgx_005a2224);
            // "tslice6.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice6_tgx_005a2218);
            // "tslice7.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice7_tgx_005a220c);
            // "tslice8.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice8_tgx_005a2200);
            // "tslice1b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice1b_tgx_005a21f0);
            // "tslice2b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice2b_tgx_005a21e0);
            // "tslice3b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice3b_tgx_005a21d0);
            // "tslice4b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice4b_tgx_005a21c0);
            // "tslice5b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice5b_tgx_005a21b0);
            // "tslice6b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice6b_tgx_005a21a0);
            // "tslice7b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice7b_tgx_005a2190);
            // "tslice8b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_tslice8b_tgx_005a2180);
            // "pick_opponent_normal.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pick_opponent_normal_tgx_005a2164);
            // "pick_opponent_large.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pick_opponent_large_tgx_005a214c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            DAT_UserTextHandlerState.allowUserTextInput = 0;
            DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_CHAT_MESSAGE);
            DAT_UserTextHandlerState.clearTextAndCursor();
            INT_00b960fc = timeGetTime();
            INT_00b95f6c = 0;
            INT_00b960f0 = INT_00b960fc;
        }

    }
}
}
