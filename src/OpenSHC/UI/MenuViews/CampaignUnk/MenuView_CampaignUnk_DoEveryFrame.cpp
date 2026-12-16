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
                if (OpenSHC::Util::Timing::TicksSinceCounterStart() == 0) {
                    return;
                }
                if (DAT_GameCore.missionNumber1to20 == 1) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    return;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_UNKNOWN_26_CAMPAIGN_RELATEDUnk, 0);
            }

        }
    }
}
}
