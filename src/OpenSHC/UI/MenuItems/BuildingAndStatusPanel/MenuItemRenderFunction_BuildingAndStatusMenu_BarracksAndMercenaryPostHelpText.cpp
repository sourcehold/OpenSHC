#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0043A8C0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_BarracksAndMercenaryPostHelpText(
            int param_1, ...)
        {
            if (DAT_BuildingsState::instance.field_0x18e04c != 0) {
                MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
            }
        }

    }
}
}
