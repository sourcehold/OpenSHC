#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B0C30
        // FUNCTION: STRONGHOLDCRUSADER 0x004B0AC0
        void RenderPeopleLeftToPlaceDisplayElement(int posX, int posY, DWORD elementState)
        {
            // "People Available to Place:"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, 44), posX, posY,
                OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 17, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(OPENSHC_MAX_UNITS - 1 - DAT_UnitsState.unitCount,
                DAT_TextManagerObject.currentXOffset / 2 + 6 + posX, posY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 17, FALSE, 0);
        }

    }
}
}
