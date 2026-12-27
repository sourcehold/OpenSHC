#include "../IntroLogos.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/BOOLEnum_00b98404.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_IntroBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_IntroStep.hpp"
#include "OpenSHC/Globals/DAT_IntroTimestamp.hpp"
#include "OpenSHC/Globals/DAT_IntroTransitionStep.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004249A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424990
        void IntroLogos::MenuItemActionHandler_IntroLogos_General(int unused)
        {
            if (DAT_MouseState.leftClickStart) {
                BOOLEnum_00b98404 = TRUE;
                return;
            }
            // a click (press, then release) skips to the next logo, and after the second one to the video
            if (!DAT_MouseState.draggingStopped || !BOOLEnum_00b98404) {
                return;
            }
            BOOLEnum_00b98404 = FALSE;
            if (DAT_IntroStep == 0) {
                DAT_IntroTransitionStep = 0;
                DAT_IntroBlendStrength = 0;
                DAT_IntroStep = 1;
                DAT_IntroTimestamp = timeGetTime();
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_INTRO_LOGOS, 0);
                return;
            }
            if (DAT_IntroStep == 1) {
                DAT_IntroTransitionStep = 0;
                DAT_IntroBlendStrength = 0;
                DAT_IntroStep = 2;
                DAT_IntroTimestamp = timeGetTime();
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_INTRO_LOGOS, 0);
                return;
            }
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_INTRO_VIDEO, 0);
        }

    }
}
}
