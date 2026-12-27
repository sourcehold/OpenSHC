#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465A10
        // FUNCTION: STRONGHOLDCRUSADER 0x00465800
        void BuildingAndStatusMenu::ActionChangeTaxes(int playerID, int taxesSetting)
        {
            DAT_GameState.playerDataArray[playerID].taxesSetting = taxesSetting;
        }

    }
}
}
