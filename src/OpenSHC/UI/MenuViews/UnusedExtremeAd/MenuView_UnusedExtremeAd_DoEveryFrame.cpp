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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E1E30
        // FUNCTION: STRONGHOLDCRUSADER 0x004E1AA0
        void UnusedExtremeAd::MenuView_UnusedExtremeAd_DoEveryFrame()
        {
            if (!OpenSHC::Util::Timing::TicksSinceCounterStart()) {
                return;
            }
            if (DAT_MouseState.rightClickStop) {
                UI::Credits::StopCreditsPlaybackAndSounds();
            }
            if (DAT_MouseState.leftClickStart
                && OpenSHC::UI::MenuItems::UnusedExtremeAd::FindCampaignMapHotspotAtMouse() == 1) {
                UI::Credits::EndCreditsSegmentAndAdvanceToNext();
                ++DAT_00ed278c;
                if (DAT_00ed278c == 3) {
                    DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
                }
            }
            OpenSHC::UI::Credits::ProcessCreditsScriptCommands();
            if (DAT_UnknownBinkIndex < DAT_UnknownBinkCount) {
                OpenSHC::UI::Credits::RenderActiveCreditsElements();
            }
            ++INT_00ed3140;
            if (DAT_UnknownBinkIndex >= DAT_UnknownBinkCount) {
                DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
            }
        }

    }
}
}
