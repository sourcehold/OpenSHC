#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Synchrony::GameCommandType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00429630
        void LobbyMenu::QueueChangeGameIntensityOrBalance()
        {
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
            DAT_GameSynchronyState::instance.field_0x1072e8 = -1;
            DAT_GameSynchronyState::instance.field_0x1072ec = -1;
        }

    }
}
}
