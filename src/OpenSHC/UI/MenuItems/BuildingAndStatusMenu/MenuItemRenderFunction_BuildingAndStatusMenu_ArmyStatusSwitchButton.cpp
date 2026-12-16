#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/MenuItems/General.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADER 0x0043FCA0
            void MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton()
            {
                OpenSHC::UI::MenuItems::General::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }

        }
    }
}
}
