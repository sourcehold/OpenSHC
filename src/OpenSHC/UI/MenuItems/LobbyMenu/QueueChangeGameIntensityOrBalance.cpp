#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Synchrony::GameCommandType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00429660
        // FUNCTION: STRONGHOLDCRUSADER 0x00429630
        void LobbyMenu::QueueChangeGameIntensityOrBalance()
        {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
            DAT_GameSynchronyState.field_0x1072e8 = -1;
            DAT_GameSynchronyState.field_0x1072ec = -1;
        }

    }
}
}
