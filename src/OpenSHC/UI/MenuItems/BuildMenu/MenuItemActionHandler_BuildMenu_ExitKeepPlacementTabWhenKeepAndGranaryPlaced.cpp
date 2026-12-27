#include "../BuildMenu.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
            using OpenSHC::UI::Enums::BuildMenuTabType;
            using OpenSHC::UI::Enums::MenuViewType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433440
            // FUNCTION: STRONGHOLDCRUSADER 0x00433200
            void MenuItemActionHandler_BuildMenu_ExitKeepPlacementTabWhenKeepAndGranaryPlaced(int param_1)
            {
                if (DAT_GameCore.activeMenuTab.buildMenuTab != (BuildMenuTabType)49) {
                    return;
                }
                if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() > 0) {
                    DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_HUNTERSHUT;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                }
            }

        }
    }
}
}
