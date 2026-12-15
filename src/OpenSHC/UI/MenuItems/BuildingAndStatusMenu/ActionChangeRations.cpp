#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00465890
        void BuildingAndStatusMenu::ActionChangeRations(int playerID, int rationsSetting)
        {
            DAT_GameState::instance.playerDataArray[playerID].rationsSetting = rationsSetting;
        }

    }
}
}
