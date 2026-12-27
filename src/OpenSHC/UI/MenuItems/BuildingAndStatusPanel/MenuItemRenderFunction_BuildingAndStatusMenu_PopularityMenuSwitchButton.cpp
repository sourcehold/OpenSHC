#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043F500
        // FUNCTION: STRONGHOLDCRUSADER 0x0043F2C0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_PopularityMenuSwitchButton(
            int param_1)
        {
            if (DAT_GameCore.popularityMessagePageCount == 1) {
                return;
            }
            if (DAT_GameCore.popularityMessagePage == 1) {
                DAT_CurrentButtonGmDataIndex = 115;
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
