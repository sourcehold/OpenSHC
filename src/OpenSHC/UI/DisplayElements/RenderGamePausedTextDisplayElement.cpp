#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1FD0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1E60
        void RenderGamePausedTextDisplayElement(int posX, int posY, DWORD elementState)
        {
            if (DAT_GameCore.gamePausedLogical == 0) {
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_GAME_PAUSED_TEXT, 0);
                return;
            }
            // "Game Paused"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_FEEDBACK, 22), posX, posY,
                OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
        }

    }
}
}
