#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0043FCA0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton()
        {
            MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
        }

    }
}
}
