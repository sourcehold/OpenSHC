#include "../DisplayElements.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B26A0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B2530
        void RenderPlayerNotRespondingDisplayElement(int posX, int posY, DWORD elementState)
        {
            DWORD const currentTime = timeGetTime();
            if (DAT_GameCore.mapU4Int0 != 0) {
                posY += 65;
            }
            // Nested, not early returns (early returns: quick_diff 0.9395 -> 0.6573)
            if (DAT_GameSynchronyState.lagNotificationTime == 0) {
                if (DAT_GameSynchronyState.isHost) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.laggingPlayerID] == -1) {
                        DAT_GameSynchronyState.lagNotificationTime = currentTime;
                        // "Timed Out"
                        DAT_GameSynchronyState.lagNotificationCode = 65;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_LAG_NOTIFICATION);
                    } else if (currentTime
                            - DAT_GameSynchronyState.connectionLagInfoArray[DAT_GameSynchronyState.laggingPlayerID].time
                        <= 10000) {
                        DAT_GameSynchronyState.lagNotificationTime = currentTime;
                        // "Back in the Game!"
                        DAT_GameSynchronyState.lagNotificationCode = 67;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_LAG_NOTIFICATION);
                    }
                }
            } else if (currentTime - DAT_GameSynchronyState.lagNotificationTime > 2000) {
                DAT_GameSynchronyState.lagNotificationTime = 0;
                DAT_GameSynchronyState.laggingPlayerID = 0;
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_PLAYER_NOT_RESPONDING, 0);
                return;
            }
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(posX - 204, posY, 408, 96);
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int const textY = posY + 20;
            int const textX = posX - 190;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_GameSynchronyState.finalResults.names[DAT_GameSynchronyState.laggingPlayerID], textX, textY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            // ": Not Responding", after the name
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 64),
                textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, TRUE, 0);
            if (DAT_GameSynchronyState.lagNotificationTime == 0) {
                DAT_ButtonX = posX;
                DAT_ButtonY = posY + 52;
                DAT_ButtonW = 180;
                DAT_ButtonH = 28;
                if (DAT_GameSynchronyState.isHost) {
                    // Seconds until the player is dropped (60 s after their last message), shown as 50 at most
                    int secondsLeft = 60
                        - (currentTime
                              - DAT_GameSynchronyState.connectionLagInfoArray[DAT_GameSynchronyState.laggingPlayerID]
                                  .time)
                            / 1000;
                    if (secondsLeft > 50) {
                        secondsLeft = 50;
                    } else if (secondsLeft < 0) {
                        secondsLeft = 0;
                    }
                    int const buttonTextY = posY + 58;
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(secondsLeft, posX - 102, buttonTextY,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    if (DAT_MouseState.isMouseInsideBox(
                            posX - DAT_ViewportRenderState.viewportState.currentCameraOffsetX,
                            posY - DAT_ViewportRenderState.viewportState.currentCameraOffsetY + 52, 180, 28)) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                        AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        // "Eject", highlighted
                        DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                     OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 91),
                            posX + 90, buttonTextY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF,
                            18, FALSE, 0);
                        if (!DAT_MouseState.leftClickStart) {
                            return;
                        }
                        DAT_GameSynchronyState.lagNotificationTime = timeGetTime();
                        // "Ejected"
                        DAT_GameSynchronyState.lagNotificationCode = 66;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_LAG_NOTIFICATION);
                        return;
                    }
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // "Eject"
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 91),
                        posX + 90, buttonTextY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18,
                        FALSE, 0);
                    return;
                }
                // "Eject", greyed out: only the host can eject
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 91),
                    posX + 90, posY + 58, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7F7F7F, 18, FALSE,
                    0);
                return;
            }
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, DAT_GameSynchronyState.lagNotificationCode),
                posX, posY + 58, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
        }

    }
}
}
