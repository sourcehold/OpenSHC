#include "../MenuHandlerState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F5010
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4C80
    void MenuHandlerState::startBuildMenuTransition(int transitionDuration)
    {
        this->buildMenuTransitionStartTime_0x30 = timeGetTime();
        this->buildMenuTransitionDuration_0x34 = transitionDuration;
        this->isBuildMenuTransitioning_0x18 = TRUE;
        this->buildMenuTransitionProgress_0x38 = 0;
        if (this->buildMenuTransitionDirection_0x2c < 0) {
            this->buildMenuTransitionDirection_0x2c = 1;
        } else {
            this->buildMenuTransitionDirection_0x2c = -1;
        }
        DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_MENU_SLIDE);
    }

}
}
