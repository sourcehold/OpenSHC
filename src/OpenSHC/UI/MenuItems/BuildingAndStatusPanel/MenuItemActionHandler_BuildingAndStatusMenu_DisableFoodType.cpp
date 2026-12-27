#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FDF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043FBB0
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_DisableFoodType(int foodType)
        {
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                return;
            }
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].isFoodTypeBanned[foodType] ^= 1;
        }

    }
}
}
