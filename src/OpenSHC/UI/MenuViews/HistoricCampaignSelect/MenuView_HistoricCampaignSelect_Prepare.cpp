#include "../HistoricCampaignSelect.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004255B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00425500
        void HistoricCampaignSelect::MenuView_HistoricCampaignSelect_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_combat.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat_tgx_005a2028);
            // "frontend_combat2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat2_tgx_005a2010);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            DWORD const now = timeGetTime();
            // the four buttons start their animation 1600 ms apart
            for (int i = 0; i < 4; ++i) {
                DAT_UIButtonDefinedData.ButtonGmDataArray[355 + i].animationStartTime_0x18 = now - (3 - i) * 1600;
            }
            INT_00b95abc = -1;
            DAT_UnknownGFXIndex = 0;
            DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        }

    }
}
}
