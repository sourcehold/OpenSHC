#include "../DisplayElement.func.hpp"

#include "OpenSHC/Globals/DAT_PointerToDisplayElementStackTop.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF750
    // FUNCTION: STRONGHOLDCRUSADER 0x004AF5E0
    DisplayElement::DisplayElement(eOnScreenText elementID, int xPos, int yPos, dword elementState,
        DisplayElementRenderFunc* renderFunction, DisplayElementPositionModifier positionModifier)
    {
        this->elementID_0x8 = elementID;
        this->x_0x0 = xPos;
        this->y_0x4 = yPos;
        this->elementState_0xc = elementState;
        this->activationTime_0x10 = 0;
        this->displayDuration_0x14 = -1;
        this->renderFunction_0x18 = renderFunction;
        this->positionModifier_0x1c = positionModifier;
        this->nextDisplayElement_0x20 = DAT_PointerToDisplayElementStackTop;
        DAT_PointerToDisplayElementStackTop = this;
    }

}
}
