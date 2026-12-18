#include "../UnusedExtremeAd.func.hpp"

#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/MenuItems/UnusedExtremeAd.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"

#include "OpenSHC/Globals/DAT_00ed278c.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00ed3140.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x004E1AA0
        void UnusedExtremeAd::MenuView_UnusedExtremeAd_DoEveryFrame()
        {
            if (!MACRO_CALL(OpenSHC::Util::Timing_Func::TicksSinceCounterStart)()) {
                return;
            }
            if (DAT_MouseState::instance.rightClickStop) {
                MACRO_CALL(UI::Credits_Func::StopCreditsPlaybackAndSounds)();
            }
            if (DAT_MouseState::instance.leftClickStart
                && MACRO_CALL(OpenSHC::UI::MenuItems::UnusedExtremeAd_Func::FindCampaignMapHotspotAtMouse)() == 1) {
                MACRO_CALL(UI::Credits_Func::EndCreditsSegmentAndAdvanceToNext)();
                ++DAT_00ed278c::instance;
                if (DAT_00ed278c::instance == 3) {
                    DAT_WindowAndDirectDraw::instance.postWindowCloseMessage = 1;
                }
            }
            MACRO_CALL(OpenSHC::UI::Credits_Func::ProcessCreditsScriptCommands)();
            if (DAT_UnknownBinkIndex::instance < DAT_UnknownBinkCount::instance) {
                MACRO_CALL(OpenSHC::UI::Credits_Func::RenderActiveCreditsElements)();
            }
            ++INT_00ed3140::instance;
            if (DAT_UnknownBinkIndex::instance >= DAT_UnknownBinkCount::instance) {
                DAT_WindowAndDirectDraw::instance.postWindowCloseMessage = 1;
            }
        }

    }
}
}
