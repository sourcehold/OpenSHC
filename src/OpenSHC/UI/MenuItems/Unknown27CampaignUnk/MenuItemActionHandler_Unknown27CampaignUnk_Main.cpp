#include "../Unknown27CampaignUnk.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004D6F20
        void Unknown27CampaignUnk::MenuItemActionHandler_Unknown27CampaignUnk_Main(int button, ...)
        {
            if (DAT_MenuTextInputState.currentModalDialog == OpenSHC::UI::Enums::MMT_NO_MENU
                && DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE && button == 10) {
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
