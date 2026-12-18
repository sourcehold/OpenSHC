#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0043A850
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_Unknown_Countdown()
        {
            DAT_GameCore::instance.countdown = 1;
        }

    }
}
}
