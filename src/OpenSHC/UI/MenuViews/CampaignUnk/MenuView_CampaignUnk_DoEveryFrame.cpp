#include "../CampaignUnk.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace CampaignUnk {

            using OpenSHC::UI::Enums::MenuViewType;

            // FUNCTION: STRONGHOLDCRUSADER 0x004D6EF0
            void MenuView_CampaignUnk_DoEveryFrame()
            {
                if (MACRO_CALL(OpenSHC::Util::Timing_Func::TicksSinceCounterStart)() == 0) {
                    return;
                }
                if (DAT_GameCore::instance.missionNumber1to20 == 1) {
                    MACRO_CALL_MEMBER(OpenSHC::Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                        OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    return;
                }
                MACRO_CALL_MEMBER(OpenSHC::Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                    OpenSHC::UI::Enums::MVT_UNKNOWN_26_CAMPAIGN_RELATEDUnk, 0);
            }

        }
    }
}
}
