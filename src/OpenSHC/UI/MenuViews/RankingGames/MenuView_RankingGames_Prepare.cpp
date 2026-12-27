#include "../RankingGames.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/RankingGames.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00ed27a0.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_StoredGameMode.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace RankingGames {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9A90
            // FUNCTION: STRONGHOLDCRUSADER 0x004D9700
            void MenuView_RankingGames_Prepare()
            {
                OpenSHC::UI::MenuItems::RankingGames::Skirmish_PrepareLeaderboardView();
                DAT_00ed27a0 = 0;
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "frontend_combat3.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat3_tgx_005a2134);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
                DAT_StoredGameMode = DAT_GameSynchronyState.currentGameMode;
            }

        }
    }
}
}
