#include "../InGameMenuIcons.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004B6500
        void InGameMenuIcons::MenuItemRenderFunction_InGameMenu_MapEventIconUnk(int param_1, ...)
        {
            DAT_ButtonUnknownZero::instance = 1;
            if (DAT_MinimapViewState::instance.spawnMomentCount != 0
                && DAT_GameCore::instance.isBinkVideoPlaying == 0) {
                DAT_ButtonUnknownZero::instance = 0;
                MACRO_CALL(OpenSHC::UI::MenuItems::ButtonRenderers_Func::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface)();
            }
        }

    }
}
}
