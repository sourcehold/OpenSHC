#include "../UnusedExtremeAd.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/MenuItems/UnusedExtremeAd.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00ed278c.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedExtremeAd {

            using OpenSHC::UI::Enums::MenuModalType;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E1DB0
            // FUNCTION: STRONGHOLDCRUSADER 0x004E1A20
            void MenuView_UnusedExtremeAd_Prepare()
            {
                OpenSHC::UI::Credits::ResetCredits();
                DAT_MenuModalComposition3.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                OpenSHC::UI::MenuItems::UnusedExtremeAd::BuildExtremeDemoIntroScript();
                OpenSHC::Util::Timing::TicksStartCounter();
                DAT_00ed278c = 0;
            }

        }
    }
}
}
