#include "../AiLordSelect.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_LobbyAddAICurrentlyHoveredAI.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1B50
        // FUNCTION: STRONGHOLDCRUSADER 0x004B19E0
        void AiLordSelect::MenuModalRenderFunction_AiLordSelect(int x, int y, int width, int height)
        {
            int yPos = y + 110;
            if (DAT_GameCore.numberOfAIsWithAIV <= 8) {
                DAT_TextureRenderCoreObject.renderLoadedGfx(19, x, y);
            } else {
                DAT_TextureRenderCoreObject.renderLoadedGfx(20, x, y);
            }
            // tested again, as the original does
            if (DAT_GameCore.numberOfAIsWithAIV > 8) {
                yPos += 76;
            }
            if (DAT_MouseState.rightClickStart) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            }
            int textX = x + 24;
            if (DAT_LobbyAddAICurrentlyHoveredAI == 0) {
                // "Highlight character for information. Click to use."
                DAT_TextManagerObject.renderMultilineText(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                              OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 401),
                    textX, yPos, 450, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
            } else {
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, DAT_LobbyAddAICurrentlyHoveredAI * 9 + 230),
                    textX, yPos, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                yPos += 30;
                int const descOffset = DAT_LobbyAddAICurrentlyHoveredAI + 384;
                DAT_TextManagerObject.renderMultilineText(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                              OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, descOffset),
                    textX, yPos, 566, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
            }
        }

    }
}
}
