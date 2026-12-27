#include "../CampaignUnk.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace CampaignUnk {

            using OpenSHC::UI::Enums::MenuViewType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D7280
            // FUNCTION: STRONGHOLDCRUSADER 0x004D6EF0
            void MenuView_CampaignMapEngland_DoEveryFrame()
            {
                if (OpenSHC::Util::Timing::TicksSinceCounterStart() == 0) {
                    return;
                }
                if (DAT_GameCore.missionNumber1to20 == 1) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
                    return;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCRIPTED_SEQUENCE, 0);
            }

        }
    }
}
}
