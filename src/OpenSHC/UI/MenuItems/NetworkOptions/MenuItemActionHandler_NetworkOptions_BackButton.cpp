#include "../NetworkOptions.func.hpp"

#include "OpenSHC/UI/MenuTextInputState.func.hpp"

#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace NetworkOptions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00494350
            // FUNCTION: STRONGHOLDCRUSADER 0x004941F0
            void MenuItemActionHandler_NetworkOptions_BackButton(int action)
            {
                if (action == 17) {
                    DAT_MenuTextInputState.popModalDialog();
                }
            }

        }
    }
}
}
