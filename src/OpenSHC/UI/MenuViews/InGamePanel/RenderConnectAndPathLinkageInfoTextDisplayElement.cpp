#include "../InGamePanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433E00
        // FUNCTION: STRONGHOLDCRUSADER 0x00433BC0
        void InGamePanel::RenderConnectAndPathLinkageInfoTextDisplayElement(int posX, int posY, DWORD tileType)
        {
            if (tileType == 1) {
                // "Connect"
                DAT_TextManagerObject.renderInGameTextWithShadow(S_CONNECT_005A25E8, posX, posY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
            } else if (tileType == 2) {
                // "Path linkage"
                DAT_TextManagerObject.renderInGameTextWithShadow(S_PATH_LINKAGE_005A25D8, posX, posY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
            }
        }

    }
}
}
