#include "../Unknown26.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace Unknown26 {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DD000
            // FUNCTION: STRONGHOLDCRUSADER 0x004DCC70
            void MenuView_ScriptedSequence_Prepare()
            {
                OpenSHC::UI::Credits::ResetCredits();
                OpenSHC::UI::MenuItems::Campaign::BuildIntroLogoSequence(
                    DAT_GameCore.missionNumber1to20, DAT_GameCore.section1066);
                OpenSHC::Util::Timing::TicksStartCounter();
            }

        }
    }
}
}
