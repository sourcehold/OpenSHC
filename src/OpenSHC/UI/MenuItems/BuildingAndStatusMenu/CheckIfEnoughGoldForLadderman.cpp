#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00465080
        void BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman()
        {
            DAT_EnoughGoldForRequestedUnit::instance
                = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                      .currentResources[OpenSHC::Game::Resources::RT_GOLD]
                >= 4;
        }

    }
}
}
