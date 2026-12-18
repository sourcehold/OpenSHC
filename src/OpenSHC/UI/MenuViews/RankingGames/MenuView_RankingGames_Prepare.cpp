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

            // FUNCTION: STRONGHOLDCRUSADER 0x004D9700
            void MenuView_RankingGames_Prepare()
            {
                MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::Skirmish_PrepareLeaderboardView)();
                DAT_00ed27a0::instance = 0;
                DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
                // "frontend_combat3.tgx"
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::loadGfxFile,
                    DAT_TextureRenderCoreObject::ptr)(s_frontend_combat3_tgx_005a2134);
                MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
                DAT_StoredGameMode::instance = DAT_GameSynchronyState::instance.currentGameMode;
            }

        }
    }
}
}
