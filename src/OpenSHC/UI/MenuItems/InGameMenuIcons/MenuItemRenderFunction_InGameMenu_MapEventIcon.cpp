#include "../InGameMenuIcons.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B6670
        // FUNCTION: STRONGHOLDCRUSADER 0x004B6500
        void InGameMenuIcons::MenuItemRenderFunction_InGameMenu_MapEventIcon(int param_1)
        {
            DAT_ButtonUnknownZero = 1;
            if (DAT_MinimapViewState.spawnMomentCount != 0 && DAT_GameCore.isBinkVideoPlaying == 0) {
                DAT_ButtonUnknownZero = 0;
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }
        }

    }
}
}
