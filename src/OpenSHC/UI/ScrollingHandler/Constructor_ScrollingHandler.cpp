#include "../ScrollingHandler.func.hpp"

#include "OpenSHC/UI/ScrollDirection.hpp"
#include "OpenSHC/UI/ScrollSpeed.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x00468A90
    ScrollingHandler::ScrollingHandler()
    {
        this->isScrolling_0x0 = FALSE;
        this->scrollRight = FALSE;
        this->rightKeyDown_0x18 = FALSE;
        this->scrollLeft = FALSE;
        this->leftKeyDown_0x1c = FALSE;
        this->scrollDown = FALSE;
        this->downKeyDown_0x20 = FALSE;
        this->scrollUp = FALSE;
        this->upKeyDown_0x24 = FALSE;
        this->scrollDirection_0x4 = OpenSHC::UI::SD_NONE;
        this->scrollAccelerationInterval = 20;
        this->scrollDistanceLimit = 40;
        this->scrollDistanceMin = 1;
        this->scrollSpeedSetting_0x38 = OpenSHC::UI::SS_NORMAL;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    ScrollingHandler::~ScrollingHandler() {}

}
}
