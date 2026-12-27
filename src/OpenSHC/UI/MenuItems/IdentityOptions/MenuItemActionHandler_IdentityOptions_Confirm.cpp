#include "../IdentityOptions.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493E90
        // FUNCTION: STRONGHOLDCRUSADER 0x00493D30
        void IdentityOptions::MenuItemActionHandler_IdentityOptions_Confirm(int button)
        {
            if (button == 17) {
                DAT_UserTextHandlerState.allowUserTextInput = 0;
                DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_NINE__FILTER_B);
                DAT_UserTextHandlerState.allowUserTextInput = 1;
                DAT_MenuTextInputState.popModalDialog();
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SHARE_PLAYER_NAME_CHANGE);
                }
            }
        }

    }
}
}
