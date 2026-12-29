#include "../IntroVideo.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/TIME_IntroVideo_Prepare.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00424AF0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00424AF0
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424AE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424AD0
        void IntroVideo::MenuView_IntroVideo_DoEveryFrame()
        {
            DWORD const now = timeGetTime();
            if (now - TIME_IntroVideo_Prepare >= 400) {
                if (DAT_MouseState.draggingStopped) {
                    DAT_BinkControlState.stopBinkPlayback(0);
                }
                if (DAT_BinkControlState.binkObjPtrArray[0] == NULL) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_GAME_START_ENTER_NAME, 0);
                }
            }
        }

    }
}
}
