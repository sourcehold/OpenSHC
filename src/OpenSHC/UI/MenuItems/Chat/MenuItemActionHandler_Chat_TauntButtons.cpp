#include "../Chat.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Chat {

            using OpenSHC::Synchrony::GameCommandType;

            // FUNCTION: STRONGHOLDCRUSADER 0x0048F850
            void MenuItemActionHandler_Chat_TauntButtons(int tauntOrMessage, ...)
            {
                DAT_GameSynchronyState.DAT_ChatTauntOrMessage = tauntOrMessage;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_TAUNT_OR_CHAT);
            }

        }
    }
}
}
