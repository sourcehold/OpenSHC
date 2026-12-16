#include "../InGameMenu.func.hpp"

#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace InGameMenu {

            // FUNCTION: STRONGHOLDCRUSADER 0x004B6500
            void MenuItemRenderFunction_InGameMenu_MapEventIconUnk(int param_1, ...)
            {
                DAT_ButtonUnknownZero = 1;
                if (DAT_MinimapViewState.spawnMomentCount != 0 && DAT_GameCore.isBinkVideoPlaying == 0) {
                    DAT_ButtonUnknownZero = 0;
                    OpenSHC::UI::MenuItems::General::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                }
            }

        }
    }
}
}
