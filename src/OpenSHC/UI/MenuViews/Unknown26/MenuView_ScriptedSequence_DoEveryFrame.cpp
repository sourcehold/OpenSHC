#include "../Unknown26.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/INT_00b95954.hpp"
#include "OpenSHC/Globals/INT_00ed3114.hpp"
#include "OpenSHC/Globals/INT_00ed3144.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace Unknown26 {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E2200
            // FUNCTION: STRONGHOLDCRUSADER 0x004E1E70
            void MenuView_ScriptedSequence_DoEveryFrame()
            {
                if (!OpenSHC::Util::Timing::TicksSinceCounterStart()) {
                    return;
                }
                if (DAT_MouseState.rightClickStop) {
                    OpenSHC::UI::Credits::StopCreditsPlaybackAndSounds();
                }
                if (DAT_MouseState.leftClickStart) {
                    OpenSHC::UI::Credits::EndCreditsSegmentAndAdvanceToNext();
                }
                OpenSHC::UI::Credits::ProcessCreditsScriptCommands();
                if (DAT_UnknownBinkIndex < DAT_UnknownBinkCount) {
                    OpenSHC::UI::Credits::RenderActiveCreditsElements();
                }
                ++INT_00ed3144;
                if (DAT_UnknownBinkIndex < DAT_UnknownBinkCount) {
                    return;
                }

                // the sequence is over: on to the next view
                // mission 1000: the intro sequence
                if (DAT_GameCore.missionNumber1to20 == 1000) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_INTRO_VIDEO, 0);
                    return;
                }
                if (DAT_GameCore.section1066 == 2) {
                    // past mission 21 first (<= 21 first: quick_diff 0.9057 -> 0.8113)
                    if (DAT_GameCore.missionNumber1to20 > 21) {
                        if (INT_00ed3114 != 0) {
                            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CAMPAIGN_MAP_ENGLAND, 0);
                            return;
                        }
                        // the end credits (switchToMenuView then plays music 38 instead of 15)
                        INT_00b95954 = 1;
                        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CREDITS, 0);
                        return;
                    }
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CAMPAIGN_MAP_ENGLAND, 0);
                    DAT_GameCore.section1066 = 0;
                    return;
                }
                if (DAT_GameCore.missionNumber1to20 == 1) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CAMPAIGN_MAP_ENGLAND, 0);
                    return;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
            }

        }
    }
}
}
