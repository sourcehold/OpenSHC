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

        using OpenSHC::Map::Buildings::BuildingType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465AA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00465820
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_ChangeRations(int rations)
        {
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                if (!OpenSHC::UI::Tutorial::Tutorial_IsActionAllowed(3, rations)) {
                    OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                    return;
                }
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(12, (BuildingType)rations);
            }
            DAT_GameSynchronyState.DAT_GameCommandParam0 = rations;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_RATIONS);
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].rationsSetting3 = rations;
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].timeTaxesOrRationsChange
                = timeGetTime();
        }

    }
}
}
