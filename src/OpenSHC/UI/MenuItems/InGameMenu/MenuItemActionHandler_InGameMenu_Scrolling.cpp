#include "../InGameMenu.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/ScrollingHandler.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_CurrentFramerate.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00434360
        // FUNCTION: STRONGHOLDCRUSADER 0x00434120
        void InGameMenu::MenuItemActionHandler_InGameMenu_Scrolling()
        {
            if (!OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                    OpenSHC::UI::Enums::DEID_DEBUG_NUMBERS)) {
                // element state -1000 updates the frame rate below without drawing the debug numbers
                OpenSHC::UI::DisplayElements::RenderDebugNumbersDisplayElement(0, 0, -1000);
            }
            if (DAT_MouseState.selectionBoxMode != 0) {
                return;
            }
            if (DAT_MouseState.rightClickState) {
                return;
            }
            int scrollDistance = DAT_ScrollingHandler.getScrollDistanceBase();
            if (scrollDistance == 0) {
                return;
            }
            // below the game speed's frame rate the step grows by speed / ((speed + frame rate) / 2), making up for
            // part of the slowdown
            if (DAT_CurrentFramerate < DAT_GameCore.gameSpeedLevel && DAT_CurrentFramerate != 0) {
                scrollDistance = DAT_GameCore.gameSpeedLevel * scrollDistance
                    / ((DAT_GameCore.gameSpeedLevel - DAT_CurrentFramerate) / 2 + DAT_CurrentFramerate);
            }
            switch (DAT_ScrollingHandler.scrollDirection_0x4) {
            case OpenSHC::UI::SD_UP:
                DAT_ViewportRenderState.viewportState.viewportY -= scrollDistance;
                break;
            case OpenSHC::UI::SD_UP_RIGHT:
                DAT_ViewportRenderState.viewportState.viewportY -= scrollDistance;
                // falls through to the step right
            case OpenSHC::UI::SD_RIGHT:
                DAT_ViewportRenderState.viewportState.viewportX += scrollDistance;
                break;
            case OpenSHC::UI::SD_DOWN_RIGHT:
                DAT_ViewportRenderState.viewportState.viewportY += scrollDistance;
                DAT_ViewportRenderState.viewportState.viewportX += scrollDistance;
                break;
            case OpenSHC::UI::SD_DOWN:
                DAT_ViewportRenderState.viewportState.viewportY += scrollDistance;
                break;
            case OpenSHC::UI::SD_DOWN_LEFT:
                DAT_ViewportRenderState.viewportState.viewportY += scrollDistance;
                DAT_ViewportRenderState.viewportState.viewportX -= scrollDistance;
                break;
            case OpenSHC::UI::SD_UP_LEFT:
                DAT_ViewportRenderState.viewportState.viewportY -= scrollDistance;
                // falls through to the step left
            case OpenSHC::UI::SD_LEFT:
                DAT_ViewportRenderState.viewportState.viewportX -= scrollDistance;
                break;
            }
            DAT_ViewportRenderState.setViewportBasedOnMapSize();
            // tutorial action 1: the player scrolled the view
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(1);
            }
        }

    }
}
}
