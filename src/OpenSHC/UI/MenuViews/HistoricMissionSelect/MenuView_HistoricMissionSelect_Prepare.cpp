#include "../HistoricMissionSelect.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00b95b2c.hpp"
#include "OpenSHC/Globals/INT_00b96100.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x00426830
        void HistoricMissionSelect::MenuView_HistoricMissionSelect_Prepare()
        {
            DAT_GameCore::instance.currentlyInGameUnk_0xa4 = FALSE;
            DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
            // "frontend_combat2.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_frontend_combat2_tgx_005a2010);
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
            DAT_GameCore::instance.section1066 = 0;
            DAT_MenuTextInputState::instance.lastListClickTime = 0;
            DAT_MenuTextInputState::instance.lastClickedListIndex = -1;
            // the campaign is four chapters of five missions
            int chapter;
            if (DAT_GameCore::instance.missionNumber1to20 < 6) {
                chapter = 0;
            } else if (DAT_GameCore::instance.missionNumber1to20 < 11) {
                chapter = 1;
            } else if (DAT_GameCore::instance.missionNumber1to20 < 16) {
                chapter = 2;
            } else {
                chapter = 3;
            }
            INT_00b95b2c::instance = chapter;
            INT_00b96100::instance = chapter * 5 + 1;
        }

    }
}
}
