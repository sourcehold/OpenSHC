#include "../General.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace General {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004344A0
            // FUNCTION: STRONGHOLDCRUSADER 0x00434260
            void MenuItemActionHandler_General_SetBuildMenuReturnTab(int param_1)
            {
                DAT_GameCore.buildMenuReturnTabType = param_1;
            }

        }
    }
}
}
