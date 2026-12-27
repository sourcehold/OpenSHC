#include "../ChooseRandomNumberOfEnemies.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AE1E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AE070
        void ChooseRandomNumberOfEnemies::MenuModalRenderFunction_ChooseRandomNumberOfEnemies(
            int x, int y, int width, int height)
        {
            // "How many opponents can you handle!"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_NEW_TEXT, 1), x + 300,
                y + 100, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
            // "This will create some random opponents for you. You can still change opponent types afterwards."
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_NEW_TEXT, 2), x + 100,
                y + 300, 400, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
        }

    }
}
}
