#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465910
        // FUNCTION: STRONGHOLDCRUSADER 0x00465700
        void BuildingAndStatusMenu::ActionQueueChangeTaxes()
        {
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSliderUI
                == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSetting2) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                if (!OpenSHC::UI::Tutorial::Tutorial_IsActionAllowed(
                        4, DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSliderUI)) {
                    // the tutorial doesn't allow the change yet: the slider goes back
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSliderUI
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSetting2;
                    OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                    return;
                }
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(13,
                    (OpenSHC::Map::Buildings::BuildingType)DAT_GameState
                        .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .taxesSliderUI);
            }
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].timeTaxesOrRationsChange
                = timeGetTime();
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSetting2
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSliderUI;
            DAT_GameSynchronyState.DAT_GameCommandParam0
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].taxesSliderUI;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_TAXES);
        }

    }
}
}
