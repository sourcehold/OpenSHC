#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AFC70
        // FUNCTION: STRONGHOLDCRUSADER 0x004AFB00
        void RenderNoTreeGrowthTextDisplayElement(int posX, int posY, DWORD elementState)
        {
            DAT_TextManagerObject.renderInGameTextWithShadow(S_NO_TREE_GROWTH_005A779C, posX, posY,
                OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
        }

    }
}
}
