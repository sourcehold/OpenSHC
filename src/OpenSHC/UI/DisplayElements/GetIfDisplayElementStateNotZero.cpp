#include "../DisplayElements.func.hpp"

#include "OpenSHC/UI/DisplayElement.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::UI::DisplayElement;
        using OpenSHC::UI::Enums::DisplayElementID;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF850
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF6E0
        BOOLEnum GetIfDisplayElementStateNotZero(DisplayElementID displayElementID)
        {
            DisplayElement* const displayElement
                = OpenSHC::UI::DisplayElements::FindDisplayElementWithID(displayElementID);
            if (displayElement != NULL) {
                return displayElement->elementState_0xc != 0;
            }
            return FALSE;
        }

    }
}
}
