#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-macros.hpp"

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
            DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_COMBAT3_TGX_005A2134);
            // "firefly-small.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_FIREFLY_SMALL_TGX_005A226C);
            // "table.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TABLE_TGX_005A2260);
            // "tslice1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE1_TGX_005A2254);
            // "tslice2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE2_TGX_005A2248);
            // "tslice3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE3_TGX_005A223C);
            // "tslice4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE4_TGX_005A2230);
            // "tslice5.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE5_TGX_005A2224);
            // "tslice6.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE6_TGX_005A2218);
            // "tslice7.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE7_TGX_005A220C);
            // "tslice8.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE8_TGX_005A2200);
            // "tslice1b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE1B_TGX_005A21F0);
            // "tslice2b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE2B_TGX_005A21E0);
            // "tslice3b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE3B_TGX_005A21D0);
            // "tslice4b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE4B_TGX_005A21C0);
            // "tslice5b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE5B_TGX_005A21B0);
            // "tslice6b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE6B_TGX_005A21A0);
            // "tslice7b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE7B_TGX_005A2190);
            // "tslice8b.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_TSLICE8B_TGX_005A2180);
            // "pick_opponent_normal.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PICK_OPPONENT_NORMAL_TGX_005A2164);
            // "pick_opponent_large.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PICK_OPPONENT_LARGE_TGX_005A214C);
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
