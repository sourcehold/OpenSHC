#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465B10
        // FUNCTION: STRONGHOLDCRUSADER 0x00465890
        void BuildingAndStatusMenu::ActionChangeRations(int playerID, int rationsSetting)
        {
            DAT_GameState.playerDataArray[playerID].rationsSetting = rationsSetting;
        }

    }
}
}
