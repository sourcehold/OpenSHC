#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00465800
        void BuildingAndStatusMenu::ActionChangeTaxes(int playerID, int taxesSetting)
        {
            DAT_GameState::instance.playerDataArray[playerID].taxesSetting = taxesSetting;
        }

    }
}
}
