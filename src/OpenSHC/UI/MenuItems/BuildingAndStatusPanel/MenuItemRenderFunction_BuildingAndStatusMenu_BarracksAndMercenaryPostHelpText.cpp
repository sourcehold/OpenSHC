#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043AB00
        // FUNCTION: STRONGHOLDCRUSADER 0x0043A8C0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_BarracksAndMercenaryPostHelpText(
            int param_1)
        {
            if (DAT_BuildingsState.menuBuildingHelpName != 0) {
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }
        }

    }
}
}
