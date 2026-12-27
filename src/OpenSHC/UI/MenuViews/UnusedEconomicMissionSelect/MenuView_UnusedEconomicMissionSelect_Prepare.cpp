#include "../UnusedEconomicMissionSelect.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426C70
        // FUNCTION: STRONGHOLDCRUSADER 0x00426C50
        void UnusedEconomicMissionSelect::MenuView_UnusedEconomicMissionSelect_Prepare()
        {
            DAT_GameCore.isInGame = FALSE;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_economics2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_economics2_tgx_005a203c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            DAT_GameCore.section1066 = 0;
            DAT_MenuTextInputState.lastListClickTime = 0;
            DAT_GameCore.missionNumber1to20 = 33;
            DAT_MenuTextInputState.lastClickedListIndex = -1;
        }

    }
}
}
