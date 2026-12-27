#include "../DisplayElements.func.hpp"

#include "OpenSHC/UI/DisplayElement.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/BOOL_RelatedToInitialGranaryAndKeepPlacement.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::UI::DisplayElement;
        using OpenSHC::UI::Enums::DisplayElementID;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF7C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF650
        void CheckDisplayElementByIDAndSetForUnlimitedDisplay(DisplayElementID displayElementID, dword elementState)
        {
            DisplayElement* const displayElement
                = OpenSHC::UI::DisplayElements::FindDisplayElementWithID(displayElementID);
            if (displayElement != NULL) {
                if (displayElement->elementState_0xc != elementState) {
                    BOOL_RelatedToInitialGranaryAndKeepPlacement = FALSE;
                }
                displayElement->elementState_0xc = elementState;
                displayElement->displayDuration_0x14 = -1;
            }
        }

    }
}
}
