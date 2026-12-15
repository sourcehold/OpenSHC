#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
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

            // FUNCTION: STRONGHOLDCRUSADER 0x004660B0
            void MenuItemActionHandler_BuildingAndStatusMenu_BuildingSleep()
            {
                if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    MACRO_CALL(OpenSHC::UI::Tutorial_Func::SetTutorialHintActiveWithTimestamp)();
                    return;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                          .buildingType;
                MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::queueCommand,
                    DAT_GameSynchronyState::ptr)(OpenSHC::Synchrony::GCT_BUILDING_SLEEP);
            }

        }
    }
}
}
