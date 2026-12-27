#include "../UnusedCreateSiege.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/INT_00b960ec.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00430CA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00430BF0
        void UnusedCreateSiege::MenuItemRenderFunction_UnusedCreateSiege_SiegeThat(int button)
        {
            if (button == -1 || DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            if (button == 5) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                return;
            }
            if ((button == 35 || button == 36) && !INT_00b960ec) {
                // "Save Map" and "Lock Map", greyed out while INT_00b960ec is 0
                AlphaAndButtonSurfaceObj.renderNonInteractingButtonBackground(0);
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, button,
                    DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 10, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_7F7F7F, 17, FALSE);
                return;
            }
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, button,
                    DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 10, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE);
                return;
            }
            DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MAPEDIT, button,
                DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 10, OpenSHC::Text::TTA_CENTER,
                OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE);
        }

    }
}
}
