#include "../MenuHandlerState.func.hpp"

#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Menu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6DB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6A20
    void MenuHandlerState::initializeUI(
        MenuIDMenuElementAddressPair* menuIDMenuElementAddressPair, UC* ucPtr, char* ptrStrongholdUCString)
    {
        this->ucPtrStruct.ucArrayPointer = ucPtr;
        this->pointerToMenuIDMenuElementAddressMap = menuIDMenuElementAddressPair;
        for (MenuIDMenuElementAddressPair* pair = menuIDMenuElementAddressPair; pair->menuID != -1; ++pair) {
            pair->menuAddress->loadMenuElements(0);
        }
        AlphaAndButtonSurfaceObj.prepareButtonAndAlphaSurface();
        DAT_MenuModalComposition1.loadAllMenuElementsOfMenuModals();
    }

}
}
