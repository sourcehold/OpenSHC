#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_DisableMercPostPortraits.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467020
        // FUNCTION: STRONGHOLDCRUSADER 0x00466E10
        void BuildingAndStatusMenu::DisableMercPostPortraits() { DAT_DisableMercPostPortraits = 1; }

    }
}
}
