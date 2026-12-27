#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FEE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043FCA0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton()
        {
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
