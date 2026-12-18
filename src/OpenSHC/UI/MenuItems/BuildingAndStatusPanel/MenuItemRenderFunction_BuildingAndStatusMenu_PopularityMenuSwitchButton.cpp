#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0043F2C0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_PopularityMenuSwitchButton(
            int param_1, ...)
        {
            if (DAT_GameCore::instance.popularityMessagePageCount == 1) {
                return;
            }
            if (DAT_GameCore::instance.popularityMessagePage == 1) {
                DAT_CurrentButtonGmDataIndex::instance = 115;
            }
            MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
        }

    }
}
}
