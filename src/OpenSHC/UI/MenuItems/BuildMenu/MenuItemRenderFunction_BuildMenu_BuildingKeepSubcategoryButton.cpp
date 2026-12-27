#include "../BuildMenu.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            using OpenSHC::Game::GameMode2;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00434470
            // FUNCTION: STRONGHOLDCRUSADER 0x00434230
            void MenuItemRenderFunction_BuildMenu_BuildingKeepSubcategoryButton(int param_1)
            {
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_ButtonUnknownZero = 1;
                    return;
                }
                DAT_ButtonUnknownZero = 0;
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }

        }
    }
}
}
