#include "../MainMenu.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MainMenuSwingSwordBool.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424DB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424DA0
        void MainMenu::MenuView_MainMenu_DoEveryFrame()
        {
            if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                DAT_UnknownGFXIndex = 0;
                // fixme: a positive remainder is cleared too, so the sword swing below never starts from here
                if (DAT_BinkControlState.binkObjPtrArray[0] == NULL
                    && DAT_GameCore.menuViewToSwitchTo == DAT_GameCore.currentMenuViewType) {
                    if (DAT_MainMenuSwingSwordBool) {
                        DAT_MainMenuSwingSwordBool = 0;
                    } else {
                        DAT_MainMenuSwingSwordBool = SEC_RNG.currentNumber1 % 3;
                        if (DAT_MainMenuSwingSwordBool > 0) {
                            DAT_MainMenuSwingSwordBool = 0;
                        }
                        SEC_RNG.nextRandomNumber1();
                    }
                    // the idle video
                    if (!DAT_MainMenuSwingSwordBool) {
                        // "richard_ambient.bik"
                        DAT_BinkControlState.playBINK(0, s_richard_ambient_bik_005a1fe4, 0, 0,
                            DAT_WindowAndDirectDraw.mainMenuBorderWidth + 508,
                            DAT_WindowAndDirectDraw.mainMenuBorderHeight + 22, 0);
                    }
                    if (DAT_MainMenuSwingSwordBool == 1) {
                        // "richard_swordswing.bik"
                        DAT_BinkControlState.playBINK(0, s_richard_swordswing_bik_005a1fc4, 0, 0,
                            DAT_WindowAndDirectDraw.mainMenuBorderWidth + 508,
                            DAT_WindowAndDirectDraw.mainMenuBorderHeight + 22, 0);
                    }
                }
            } else {
                DAT_UnknownGFXIndex = 1;
                if (DAT_BinkControlState.binkObjPtrArray[0] != NULL) {
                    DAT_BinkControlState.stopBinkPlayback(0);
                }
            }
            // the background, centred
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_UnknownGFXIndex,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].height)
                    / 2);
            // the version, "V1.41", in the bottom left corner
            char version[100];
            // "V1.%d"
#ifdef OPENSHC_EXTREME
            OpenSHC::OS::_sprintf(version, S_V1_D_1_E_005A1FE8, 41);
#else
            OpenSHC::OS::_sprintf(version, s_V1_d_005a1fdc, 41);
#endif
            DAT_TextManagerObject.renderTextToScreen(version, DAT_MenuHandlerState.x + 2, DAT_MenuHandlerState.y + 588,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_7CAAAF, 19, FALSE, 0);
        }

    }
}
}
