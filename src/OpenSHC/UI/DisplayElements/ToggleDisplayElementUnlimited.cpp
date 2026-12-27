#include "../DisplayElements.func.hpp"

#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/DisplayElement.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::UI::DisplayElement;
        using OpenSHC::UI::Enums::DisplayElementID;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF820
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF6B0
        void ToggleDisplayElementUnlimited(DisplayElementID displayElementID, uint toggleValue)
        {
            DisplayElement* const displayElement
                = OpenSHC::UI::DisplayElements::FindDisplayElementWithID(displayElementID);
            if (displayElement != NULL) {
                displayElement->displayDuration_0x14 = -1;
                displayElement->elementState_0xc = displayElement->elementState_0xc != 0 ? 0 : toggleValue;
            }
        }

    }
}
}
