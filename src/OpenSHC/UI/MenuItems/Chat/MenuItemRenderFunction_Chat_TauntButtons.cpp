#include "../Chat.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004801B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047FFE0
        void Chat::MenuItemRenderFunction_Chat_TauntButtons(int taunt)
        {
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            if (taunt < 10) {
                DAT_TextManagerObject.renderNumberToScreenWithBlend(taunt, DAT_ButtonX + 12, DAT_ButtonY + 9,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
            } else {
                DAT_TextManagerObject.renderNumberToScreenWithBlend(taunt, DAT_ButtonX + 9, DAT_ButtonY + 9,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
            }
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_GameSynchronyState.DAT_InsultTextIndex = taunt;
            }
        }

    }
}
}
