#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            using OpenSHC::Game::GameMode2;
            using OpenSHC::Synchrony::GameCommandType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004662C0
            // FUNCTION: STRONGHOLDCRUSADER 0x004660B0
            void MenuItemActionHandler_BuildingAndStatusMenu_BuildingSleep()
            {
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_BUILDING_SLEEP);
            }

        }
    }
}
}
