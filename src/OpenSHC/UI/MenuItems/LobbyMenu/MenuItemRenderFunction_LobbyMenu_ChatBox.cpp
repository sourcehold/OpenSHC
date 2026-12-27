#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042ACC0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042AC90
        void LobbyMenu::MenuItemRenderFunction_LobbyMenu_ChatBox(int buttonID)
        {
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                return;
            }
            if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE
                && DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_SEND_MAP_TO
                && DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_RECEIVE_MAP_FROM
                && OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            int const blend = DAT_ButtonBackgroundBlendStrength - 32;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // Nested, not early returns (early returns: quick_diff 0.9671 -> 0.6184)
            if (buttonID != -3) {
                if (buttonID != -2) {
                    // the waiting room's texts, and for -1 the player's own name
                    if (buttonID != -1) {
                        DAT_TextManagerObject.renderTextFromTextGroupWithShadow(
                            OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, buttonID, DAT_ButtonX, DAT_ButtonY + 6,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_00A2FF,
                            OpenSHC::Rendering::Colors::COL_003E66, 17, FALSE, blend * 32 / 32 + 32);
                        return;
                    }
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.currentPlayerSlotID], DAT_ButtonX,
                        DAT_ButtonY + 6, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_00A2FF,
                        OpenSHC::Rendering::Colors::COL_003E66, 17, FALSE, blend * 32 / 32 + 32);
                    return;
                }
                // -2: the line being typed, with the cursor behind it
                DAT_PencilRenderCore.drawBlendedBlackBox(DAT_ButtonX, DAT_ButtonY + 2, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY - 2, blend * 16 / 32 + 32);
                int const cursorX = DAT_UserTextHandlerState.getTextWidthUntilCurrentCursor();
                if (DAT_00b960dc == 0) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 6 + cursorX, DAT_ButtonY + 2,
                        DAT_ButtonX + 7 + cursorX, DAT_ButtonH + DAT_ButtonY - 2, COL_DARK_LIME.shortValue);
                }
                // the blend strength read again after the calls (the blend local: quick_diff 0.9671 -> 0.8803)
                DAT_TextManagerObject.renderInGameTextWithShadow(DAT_UserTextHandlerState.getCurrentText(),
                    DAT_ButtonX + 8, DAT_ButtonY + 5, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF,
                    OpenSHC::Rendering::Colors::COL_000000, 19, FALSE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                return;
            }
            // -3: the chat messages
            DAT_PencilRenderCore.drawBlendedBlackBox(DAT_ButtonX, DAT_ButtonY + 3, DAT_ButtonW + DAT_ButtonX,
                DAT_ButtonH + DAT_ButtonY, blend * 16 / 32 + 32);
            DAT_GameSynchronyState.renderChatMessageList(
                DAT_ButtonX + 8, DAT_ButtonH + DAT_ButtonY - 31, DAT_GameSynchronyState.chatScrollOffset);
        }

    }
}
}
