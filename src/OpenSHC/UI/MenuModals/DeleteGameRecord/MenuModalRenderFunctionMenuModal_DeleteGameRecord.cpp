#include "../DeleteGameRecord.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA050
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9CC0
        void DeleteGameRecord::MenuModalRenderFunctionMenuModal_DeleteGameRecord(int x, int y, int width, int height)
        {
            if ((DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_FRENCH)
                && (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_SPANISH)) {
                // "Delete Game Record?"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 13, x, y, width, height);
                return;
            }
            DAT_PencilRenderCore.drawHeaderBanner(x, y, width, height);
            int const centerX = width / 2 + x;
            // "Delete Game Record?"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 13), centerX,
                y + 27, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE, 0);
        }

    }
}
}
