#include "../SaveMap.func.hpp"

#include "OpenSHC/UI/MenuItems/SaveLoadMap.func.hpp"

#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace SaveMap {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00494A80
            // FUNCTION: STRONGHOLDCRUSADER 0x00494920
            void MenuItemActionHandler_SaveMap_ReturnKeySave(int param_1)
            {
                int const returnPressed = DAT_UserTextHandlerState.returnPressed;
                DAT_UserTextHandlerState.returnPressed = 0;
                if (returnPressed != 0) {
                    OpenSHC::UI::MenuItems::SaveLoadMap::MenuItemActionHandler_SaveLoadMap_Buttons(3);
                }
            }

        }
    }
}
}
