#include "../CrusadeMissionIntro.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D8FA0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8C10
        void CrusadeMissionIntro::MenuItemActionHandler_CrusadeMissionIntro_Main(int button)
        {
            if (button == 10) {
                if (DAT_GameCore.gameSuspended == 1) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                    DAT_MouseState.resetMouseButtonStates();
                    return;
                }
                // the next mission of the trail, while there is one: 20, 30 and 50 missions long
                // one call per trail, which MSVC merges (one call with mission and length locals: 100.0% -> 80.9%)
                if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                    if (DAT_GameCore.extremeTrailProgress < 20) {
                        OpenSHC::Game::Skirmish::SetupSkirmishMode(DAT_GameCore.extremeTrailProgress);
                    }
                } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                    if (DAT_GameCore.warchestTrailProgress < 30) {
                        OpenSHC::Game::Skirmish::SetupSkirmishMode(DAT_GameCore.warchestTrailProgress);
                    }
                } else {
                    if (DAT_GameCore.skirmishTrailProgress < 50) {
                        OpenSHC::Game::Skirmish::SetupSkirmishMode(DAT_GameCore.skirmishTrailProgress);
                    }
                }
                DAT_MouseState.resetMouseButtonStates();
                return;
            }
            if (button == 11) {
                if (DAT_GameCore.gameSuspended == 1) {
                    // the yes/no dialog asks "Quit Mission"
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
                    DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                    return;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CRUSADE_MAP, 0);
            }
        }
    }
}
}
