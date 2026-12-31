#include "../Unknown60.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00424C00
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00424C00
        void Unknown60::MenuModalRenderFunction_Unknown60(int x, int y, int width, int height)
        {
            DAT_PencilRenderCore.drawHeaderTextBanner(
                OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_SUBTEXT, 2, x, y, width, height);
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_SUBTEXT, 1),
                x + 250, y + 95, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        }

    }
}
}
