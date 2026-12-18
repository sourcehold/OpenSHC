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

            // FUNCTION: STRONGHOLDCRUSADER 0x004E1A20
            void MenuView_UnusedExtremeAd_Prepare()
            {
                MACRO_CALL(OpenSHC::UI::Credits_Func::ResetCredits)();
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuModalComposition_Func::activateModalDialog,
                    DAT_MenuModalComposition3::ptr)(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                MACRO_CALL(OpenSHC::UI::MenuItems::UnusedExtremeAd_Func::BuildExtremeDemoIntroScript)();
                MACRO_CALL(OpenSHC::Util::Timing_Func::TicksStartCounter)();
                DAT_00ed278c::instance = 0;
            }

        }
    }
}
}
