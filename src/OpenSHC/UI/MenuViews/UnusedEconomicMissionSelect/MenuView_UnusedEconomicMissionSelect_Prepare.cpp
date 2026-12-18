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

        // FUNCTION: STRONGHOLDCRUSADER 0x00426C50
        void UnusedEconomicMissionSelect::MenuView_UnusedEconomicMissionSelect_Prepare()
        {
            DAT_GameCore::instance.currentlyInGameUnk_0xa4 = FALSE;
            DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
            // "frontend_economics2.tgx"
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::loadGfxFile,
                DAT_TextureRenderCoreObject::ptr)(s_frontend_economics2_tgx_005a203c);
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
            DAT_GameCore::instance.section1066 = 0;
            DAT_MenuTextInputState::instance.lastListClickTime = 0;
            DAT_GameCore::instance.missionNumber1to20 = 33;
            DAT_MenuTextInputState::instance.lastClickedListIndex = -1;
        }

    }
}
}
