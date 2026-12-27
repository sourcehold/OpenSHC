#include "../CustomScenarios.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00425F50
        // FUNCTION: STRONGHOLDCRUSADER 0x00425EA0
        void CustomScenarios::MenuView_CustomScenarios_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_builder.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder_tgx_005a2084);
            // "frontend_builder2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder2_tgx_005a206c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            DWORD const now = timeGetTime();
            // the four buttons start their animation 1600 ms apart
            for (int i = 0; i < 4; ++i) {
                DAT_UIButtonDefinedData.ButtonGmDataArray[364 + i].animationStartTime_0x18 = now - (3 - i) * 1600;
            }
            INT_00b95abc = -1;
            DAT_MenuTextInputState.dialogResult = 0;
            DAT_GameCore.missionNumber1to20 = 0;
            DAT_GameCore.mapLoadedForEditor = FALSE;
            DAT_GameCore.gameMode_2 = Game::GM_EDITOR;
            INT_00b960e4 = FALSE;
            if (DAT_GameSynchronyState.currentPlayerSlotID == 0) {
                DAT_GameSynchronyState.currentPlayerSlotID = 1;
            }
            DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
            DAT_GameState.resetTeams();
            DAT_UnknownGFXIndex = 0;
            DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_HUNTERSHUT;
        }

    }
}
}
