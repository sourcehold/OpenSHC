#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95950.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0042AE90
        void LobbyMenu::MenuItemRenderFunction_LobbyMenu_NonBoxedButtons(int buttonID, ...)
        {
            if (OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            // while the round table or an AI lord select is open, only some buttons stay live
            if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE) {
                if (buttonID != 2 && buttonID != 3 && buttonID != -20 && buttonID != -1 && buttonID != -2) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
            } else if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT) {
                if (buttonID != 2 && buttonID != -20 && buttonID != -1 && buttonID != -2 && buttonID != -200
                    && buttonID != -201) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // every human player in the lobby is ready (buttons 1 and 4); declared in those cases the match is lost
            BOOLEnum allReady = TRUE;
            DAT_ButtonUnknownZero = FALSE;
            switch (buttonID) {
            // the scroll buttons (up, down): -1 / -2 the chat, -10 / -11 the map list, -100 / -101 the map description
            // six cases in this order (-11 and -101 may swap): the compiler joins them itself; joined here, no match
            case -10:
                DAT_PencilRenderCore.renderUpDownButtonUnk(0, DAT_ButtonBackgroundBlendStrength);
                break;
            case -1:
                // the chat's scroll buttons are not drawn in a single-player skirmish
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    break;
                }
                DAT_PencilRenderCore.renderUpDownButtonUnk(0, DAT_ButtonBackgroundBlendStrength);
                break;
            case -11:
                DAT_PencilRenderCore.renderUpDownButtonUnk(1, DAT_ButtonBackgroundBlendStrength);
                break;
            case -2:
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    break;
                }
                DAT_PencilRenderCore.renderUpDownButtonUnk(1, DAT_ButtonBackgroundBlendStrength);
                break;
            case -100:
                DAT_PencilRenderCore.renderUpDownButtonUnk(0, DAT_ButtonBackgroundBlendStrength);
                break;
            case -101:
                DAT_PencilRenderCore.renderUpDownButtonUnk(1, DAT_ButtonBackgroundBlendStrength);
                break;
            // 1: the host's Load button, lit once every human player is ready and checkPlayerSetValid gives 2 or more
            case 1: {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    break;
                }
                if (!DAT_GameSynchronyState.isHost) {
                    DAT_ButtonUnknownZero = TRUE;
                    break;
                }
                for (int i = 1; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++i) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] != -1
                        && DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[i] == 0) {
                        allReady = FALSE;
                        break;
                    }
                }
                if (DAT_GameSynchronyState.checkPlayerSetValid() >= 2 && allReady) {
                    // the fade written the long way round, for the match; it comes back to the blend strength itself
                    OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                } else {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                        (DAT_ButtonBackgroundBlendStrength - 32) * 16 / 32 + 32);
                }
                break;
            }
            // 2: Main Menu (leave the lobby), always lit
            case 2:
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                break;
            // 3: a Ready text button (its click toggles ready, as -20's does); the text is lighter while it is
            // interacted with
            case 3:
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    break;
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(
                    DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                // two calls: one call with the colour chosen in it compiles without the branch
                // "Ready" (the button's own number, 3)
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, buttonID,
                        DAT_ButtonW / 2 + DAT_ButtonX - 10, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, buttonID,
                        DAT_ButtonW / 2 + DAT_ButtonX - 10, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                }
                break;
            // -20: the Ready picture button
            case -20:
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_ButtonUnknownZero = TRUE;
                    break;
                }
                // cleared again, as the original does
                DAT_ButtonUnknownZero = FALSE;
                if (DAT_GameSynchronyState.DAT_TwoIfNotHost != 2) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                // a player who is not ready yet gets the next picture
                if (DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.currentPlayerSlotID]
                    == 0) {
                    ++DAT_CurrentButtonGmDataIndex;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                break;
            // 4: the host's Launch Game button, lit once every human player is ready, checkPlayerSetValid gives 2 or
            // more and the selected map's entry is above zero
            case 4: {
                if (!DAT_GameSynchronyState.isHost) {
                    DAT_ButtonUnknownZero = TRUE;
                    break;
                }
                for (int i = 1; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++i) {
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] != -1
                        && DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[i] == 0) {
                        allReady = FALSE;
                        break;
                    }
                }
                if (DAT_GameSynchronyState.checkPlayerSetValid() < 2) {
                    allReady = FALSE;
                }
                int strength = 32;
                if (!allReady
                    || DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                            + DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                        < 0
                    || DAT_GameSynchronyState.unknownMapRelatedReceivedDataArray[DAT_MenuTextInputState
                               .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                                   + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected]]
                        <= 0) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    strength = 16;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                    32 - (32 - DAT_ButtonBackgroundBlendStrength) * strength / 32);
                break;
            }
            // -200: the keeps on the map preview; the one under the mouse is remembered
            case -200:
                for (int i = 0; i < countof(DAT_GameCore.keepPositions); ++i) {
                    if (DAT_GameCore.keepPositions[i].x >= 0
                        && DAT_MouseState.screenSpaceX
                            >= DAT_GameCore.keepPositions[i].x + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 572
                        && DAT_MouseState.screenSpaceX
                            <= DAT_GameCore.keepPositions[i].x + DAT_WindowAndDirectDraw.mainMenuBorderWidth + 595
                        && DAT_MouseState.screenSpaceY
                            >= DAT_GameCore.keepPositions[i].y + DAT_WindowAndDirectDraw.mainMenuBorderHeight + 3
                        && DAT_MouseState.screenSpaceY
                            <= DAT_GameCore.keepPositions[i].y + DAT_WindowAndDirectDraw.mainMenuBorderHeight + 35) {
                        INT_00b95950 = i;
                        return;
                    }
                }
                break;
            // 105: the host's Send Map button, drawn only while the selected map's entry is zero and no map file is
            // being received
            case 105:
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    break;
                }
                if (!DAT_GameSynchronyState.isHost || DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected < 0
                    || DAT_GameSynchronyState.unknownMapRelatedReceivedDataArray[DAT_MenuTextInputState
                               .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                                   + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected]]
                        != 0
                    || DAT_GameSynchronyState.DAT_MapFileReceivingState != 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    break;
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(
                    DAT_ButtonBackgroundBlendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                // two calls, as for button 3
                // "Send Map"
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 105,
                        DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                } else {
                    DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 105,
                        DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                        (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                }
                break;
            // 413: Skirmish Masters (the rankings), shown only in a single-player skirmish
            case 413:
                // cleared again, as the original does
                DAT_ButtonUnknownZero = FALSE;
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    DAT_ButtonUnknownZero = TRUE;
                    break;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlendingUnk(
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                break;
            }
        }

    }
}
}
