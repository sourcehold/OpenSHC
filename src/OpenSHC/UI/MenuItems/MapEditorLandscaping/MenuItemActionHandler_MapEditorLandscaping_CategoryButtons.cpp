#include "../MapEditorLandscaping.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace MapEditorLandscaping {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00431510
            // FUNCTION: STRONGHOLDCRUSADER 0x00431460
            void MenuItemActionHandler_MapEditorLandscaping_CategoryButtons(int category)
            {
                // -1 opens the pause menu when no dialog is open.
                if (category == -1) {
                    if (DAT_MenuTextInputState.currentModalDialog == Enums::MMT_NO_MENU) {
                        DAT_MenuTextInputState.activateModalDialogAndClearText(Enums::MMT_PAUSE_MENU);
                    }
                    return;
                }
                // On a multiplayer map the feature tab opens its multiplayer version.
                if (category == Map::M_MAPPER_SUB_MODE_FEATURE && DAT_GameCore.U2_mapType_singleOrMulti >= 1) {
                    category = Map::M_MAPPER_SUB_MODE_FEATURE_MP;
                }
                if (DAT_GameCore.currentMenuViewType == Enums::MVT_MAP_EDITOR_LANDSCAPING
                    && category == DAT_GameCore.activeMenuTab.buildMenuTab) {
                    return;
                }
                DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = category;
                DAT_GameCore.switchToMenuView(Enums::MVT_MAP_EDITOR_LANDSCAPING, 0);
                DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
            }

        }
    }
}
}
