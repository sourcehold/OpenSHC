#include "../Unknown60.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00424C60
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00424C60
        void Unknown60::MenuItemActionHandler_Unknown60_Buttons(int button)
        {
            if (button == 8) {
                // on to the name entry once the notice is done
                if (isUnknown60Done()) {
                    DAT_MenuModalComposition1.activateModalDialog((UI::Enums::MenuModalType)-1, FALSE);
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_GAME_START_ENTER_NAME, 0);
                }
            } else if (button == -1) {
                // quit
                DAT_WindowAndDirectDraw.postWindowCloseMessage = TRUE;
            }
        }

    }
}
}
