#include "../Chat.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/RoundedBoxEdgeRoundingLevel.hpp"

#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABE90
        // FUNCTION: STRONGHOLDCRUSADER 0x004ABD20
        void Chat::MenuModalRenderFunction_Chat(int x, int y, int width, int height)
        {
            int const titleY = y + 25;
            int const titleX = x + 20;
            // "Chat"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 30),
                titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 15, FALSE, 0);
            int const cursorX = DAT_UserTextHandlerState.getTextWidthUntilCurrentCursor();
            DAT_PencilRenderCore.drawBoxWithRoundedEdges(
                x + 20, y + 191, x - 330 + width, y + 216, OpenSHC::UI::Enums::RBERL_SLIGHT);
            if (DAT_GameSynchronyState.DAT_InsultTextIndex == 0) {
                DAT_PencilRenderCore.drawColorBox(
                    x + 25 + cursorX, y + 193, x + 26 + cursorX, y + 213, COL_DARK_LIME.shortValue);
            }
            if (DAT_UserTextHandlerState.textArrayIndex != OpenSHC::Text::TAIT_CHAT_MESSAGE) {
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_CHAT_MESSAGE);
            }
            if (DAT_GameSynchronyState.DAT_InsultTextIndex != 0) {
                int const fontSize = DAT_UserTextHandlerState.getCurrentFontSize();
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_INSULTS, DAT_GameSynchronyState.DAT_InsultTextIndex),
                    x + 25, y + 199, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, fontSize, FALSE,
                    0);
            } else {
                int const fontSize = DAT_UserTextHandlerState.getCurrentFontSize();
                // fetched before the other arguments, as the original does
                TCHAR* const currentText = DAT_UserTextHandlerState.getCurrentText();
                DAT_TextManagerObject.renderTextToScreen(currentText, x + 25, y + 199, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, fontSize, FALSE, 0);
            }
            DAT_GameSynchronyState.DAT_InsultTextIndex = 0;
        }

    }
}
}
