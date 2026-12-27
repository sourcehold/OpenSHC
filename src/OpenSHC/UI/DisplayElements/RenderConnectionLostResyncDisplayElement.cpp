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

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AFF80
        // FUNCTION: STRONGHOLDCRUSADER 0x004AFE10
        void RenderConnectionLostResyncDisplayElement(int posX, int posY, DWORD elementState)
        {
            if (DAT_GameCore.mapU4Int0 != 0) {
                posY += 65;
            }
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(
                posX - 204, posY, 408, (DAT_GameSynchronyState.connectionInfoExpanded * 3 + 12) * 16);
            int const titleY = posY + 15;
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Connection lost"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 49),
                posX, titleY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE, 0);
            if (DAT_GameSynchronyState.isHost) {
                // "Sending game state"
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 50),
                    posX, posY + 45, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            } else {
                // "Receiving game state"
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 51),
                    posX, posY + 45, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            }
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_PencilRenderCore.drawBorderBox(posX - 171, posY + 74, posX + 171, posY + 91, COL_WHITE.shortValue);
            DAT_PencilRenderCore.dimBox(posX - 170, posY + 75, posX + 170, posY + 90);
            if ((DAT_GameSynchronyState.currentPacketTotalSize != 0)
                && (DAT_GameSynchronyState.resyncTransferTotalSize != 0)) {
                DAT_PencilRenderCore.drawColorBox(posX - 170, posY + 75,
                    ((int)(DAT_GameSynchronyState.currentPacketTotalSize) * 340)
                            / (int)(DAT_GameSynchronyState.resyncTransferTotalSize)
                        - 170 + posX,
                    posY + 90, COL_VERY_SOFT_YELLOW.shortValue);
            }
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes != 0) {
                if (DAT_GameSynchronyState.lastAutoSaveTime == 0 || DAT_GameSynchronyState.syncCheckStartTime == 0
                    || DAT_GameSynchronyState.syncCheckStartTime <= DAT_GameSynchronyState.lastAutoSaveTime) {
                    // "Auto save is on"
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 54),
                        posX, posY + 110, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                        0);
                } else {
                    int const autoSaveY = posY + 110;
                    // "Auto save is on"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 54, posX - 3, autoSaveY,
                        OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE);
                    // "Last saved:"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 55, posX + 3, autoSaveY,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE);
                    uint minutes
                        = (DAT_GameSynchronyState.syncCheckStartTime - DAT_GameSynchronyState.lastAutoSaveTime) / 60000;
                    if (minutes < 1) {
                        minutes = 1;
                    }
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(minutes, posX + 9, autoSaveY,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, TRUE, 0);
                    // "minutes."
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 56, posX + 10, autoSaveY,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, TRUE);
                }
            } else {
                // "Auto save is off"
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 53),
                    posX, posY + 110, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            }
            // the cancel button's left edge, which is also where the Yes text is centred
            int const leftX = posX - 100;
            DAT_ButtonX = leftX;
            DAT_ButtonY = posY + 150;
            DAT_ButtonW = 200;
            DAT_ButtonH = 28;
            // "Cancel game"
            if (DAT_GameSynchronyState.isHost) {
                if (!DAT_GameSynchronyState.connectionInfoExpanded) {
                    if (DAT_MouseState.isMouseInsideBox(
                            (posX - DAT_ViewportRenderState.viewportState.currentCameraOffsetX) - 100,
                            (posY - DAT_ViewportRenderState.viewportState.currentCameraOffsetY) + 150, 200, 28)) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                        AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        DAT_TextManagerObject.renderTextToScreen(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 52),
                            posX, posY + 156, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                            FALSE, 0);
                        if (DAT_MouseState.leftClickStart) {
                            DAT_GameSynchronyState.connectionInfoExpanded = TRUE;
                        }
                        return;
                    }
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 52),
                        posX, posY + 156, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                        0);
                    return;
                }
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 52),
                    posX, posY + 156, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_ButtonY = posY + 198;
                DAT_ButtonX = posX - 150;
                DAT_ButtonW = 100;
                DAT_ButtonH = 28;
                // "Yes"
                if (DAT_MouseState.isMouseInsideBox(
                        (posX - DAT_ViewportRenderState.viewportState.currentCameraOffsetX) - 150,
                        (posY - DAT_ViewportRenderState.viewportState.currentCameraOffsetY) + 198, 150, 28)) {
                    DAT_ButtonCurrentlyInteracting = TRUE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 22),
                        leftX, posY + 204, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                        0);
                    if (DAT_MouseState.leftClickStart) {
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_KILL_GAME);
                    }
                } else {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 22),
                        leftX, posY + 204, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                        0);
                }
                DAT_ButtonY = posY + 198;
                DAT_ButtonX = posX + 50;
                DAT_ButtonW = 100;
                DAT_ButtonH = 28;
                // "No"
                if (DAT_MouseState.isMouseInsideBox(
                        (posX - DAT_ViewportRenderState.viewportState.currentCameraOffsetX) + 50,
                        (posY - DAT_ViewportRenderState.viewportState.currentCameraOffsetY) + 198, 150, 28)) {
                    DAT_ButtonCurrentlyInteracting = TRUE;
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 23),
                        posX + 100, posY + 204, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                        FALSE, 0);
                    if (DAT_MouseState.leftClickStart) {
                        DAT_GameSynchronyState.connectionInfoExpanded = FALSE;
                    }
                    return;
                }
                DAT_ButtonCurrentlyInteracting = FALSE;
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 23),
                    posX + 100, posY + 204, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18,
                    FALSE, 0);
            } else {
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 52),
                    posX, posY + 156, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7F7F7F, 18, FALSE, 0);
            }
        }

    }
}
}
