#include "../ProgressBarBox.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/TIME_LoadSaveBar.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004937F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00493690
        void ProgressBarBox::RenderLoadAndSaveBar(int progressValueUnk)
        {
            DWORD const currentTime = timeGetTime();
            // Redrawn every 30 ms at most
            if ((int)(currentTime - TIME_LoadSaveBar) <= 30) {
                return;
            }
            TIME_LoadSaveBar = currentTime;
            // The progress is per mille: the bar is 300 pixels wide when full and 15 high
            int const barWidth = (progressValueUnk * 300) / 1000;
            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_PencilRenderCore.drawColorBox(DAT_MenuTextInputState.progressBarX,
                    DAT_MenuTextInputState.progressBarY, DAT_MenuTextInputState.progressBarX + barWidth,
                    DAT_MenuTextInputState.progressBarY + 15, COL_VERY_SOFT_YELLOW.shortValue);
                // One store of 1 for both paths (as an if/else with a store each: quick_diff 0.9459 -> 0.8742)
                BOOLEnum const siegeTowerOrShieldTab
                    = DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                    || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD;
                if (siegeTowerOrShieldTab) {
                    DAT_WindowAndDirectDraw.pendingBltMode = 2;
                }
                if (!siegeTowerOrShieldTab
                    || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                    DAT_WindowAndDirectDraw.pendingBltMode = 1;
                }
                DAT_WindowAndDirectDraw.renderBltAndFlip(1);
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            } else {
                DAT_PencilRenderCore.drawColorBox(DAT_MenuTextInputState.progressBarX,
                    DAT_MenuTextInputState.progressBarY, DAT_MenuTextInputState.progressBarX + barWidth,
                    DAT_MenuTextInputState.progressBarY + 15, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_WindowAndDirectDraw.bltScreenMenuSurfaceToScreen(DAT_MenuTextInputState.progressBarX,
                    DAT_MenuTextInputState.progressBarY, DAT_MenuTextInputState.progressBarX + 300,
                    DAT_MenuTextInputState.progressBarY + 15);
            }
        }

    }
}
}
