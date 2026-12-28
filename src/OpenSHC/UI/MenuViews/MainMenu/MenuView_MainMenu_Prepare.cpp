#include "../MainMenu.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MainMenuSwingSwordBool.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424C50
        // FUNCTION: STRONGHOLDCRUSADER 0x00424C40
        void MainMenu::MenuView_MainMenu_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_main.tgx"
#ifdef OPENSHC_EXTREME
            DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_MAIN_EXTREME_TGX_005A1FB4);
#else
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_main_tgx_005a1fb0);
#endif
            // "frontend_main2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_main2_tgx_005a1f9c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            INT_00b95abc = -1;
            DAT_UnknownGFXIndex = 0;
            DAT_GameCore.isInGame = FALSE;
            DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_CAMPAIGN_MISSION;
            DAT_MainMenuSwingSwordBool = 0;
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition3.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_GameState.mapAndTime.difficulty = 1;
            DAT_GameCore.missionDifficulty_3 = 1;
        }

    }
}
}
