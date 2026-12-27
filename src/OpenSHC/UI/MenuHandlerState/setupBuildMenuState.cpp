#include "../MenuHandlerState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F4FF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4C60
    void MenuHandlerState::setupBuildMenuState(dword const017, dword const516)
    {
        this->isBuildMenuTransitioning_0x18 = FALSE;
        this->buildMenuBackgroundLeftShift_0x24 = 0;
        this->buildMenuTransitionDirection_0x2c = -1;
        this->const017 = const017;
        this->const516 = const516;
    }

}
}
