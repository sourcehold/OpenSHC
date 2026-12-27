#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AFBF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004AFA80
    void DisplayElements::RenderMissionNumberDisplayElement(int posX, int posY, DWORD MissionNumPlus1Unk)
    {
        int const missionNumber = MissionNumPlus1Unk - 1;
        if (missionNumber == 0) {
            // "Mission : Defaults"
            DAT_TextManagerObject.renderInGameTextWithShadow(s_Mission___Defaults_005a7788, posX, posY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 0, 15, FALSE, 0);
            return;
        }
        // "Mission :"
        DAT_TextManagerObject.renderInGameTextWithShadow(s_Mission___005a777c, posX, posY, OpenSHC::Text::TTA_LEFT,
            OpenSHC::Rendering::Colors::COL_0080FF, 0, 15, FALSE, 0);
        DAT_TextManagerObject.renderNumberWithShadow(missionNumber, posX + 3, posY, OpenSHC::Text::TTA_LEFT,
            OpenSHC::Rendering::Colors::COL_0080FF, 0, 15, TRUE, 0);
    }

}
}
