#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465300
        // FUNCTION: STRONGHOLDCRUSADER 0x004650F0
        void BuildingAndStatusMenu::CheckIfEnoughGoldForTunneler()
        {
            DAT_EnoughGoldForRequestedUnit = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                                 .currentResources[OpenSHC::Game::Resources::RT_GOLD]
                >= 30;
        }

    }
}
}
