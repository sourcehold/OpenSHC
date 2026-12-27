#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B0930
        // FUNCTION: STRONGHOLDCRUSADER 0x004B07C0
        void RenderGameSpeedTextDisplayElement(int posX, int posY, DWORD elementState)
        {
            // "Game Speed"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_FEEDBACK, 23), posX - 3,
                posY, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 17, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.gameSpeedLevel, posX, posY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 17, FALSE, 0);
        }

    }
}
}
