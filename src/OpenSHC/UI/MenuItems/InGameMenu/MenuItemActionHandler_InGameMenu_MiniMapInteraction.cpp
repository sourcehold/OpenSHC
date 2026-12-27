#include "../InGameMenu.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_00ed31d0.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004344B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00434270
        void InGameMenu::MenuItemActionHandler_InGameMenu_MiniMapInteraction(int mouseButtonUnk)
        {
            if (mouseButtonUnk == 2
                && (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_SOLDIERS
                    || DAT_TileMapState.unitSelectionMode != 1)) {
                DAT_StopHandlingMenuItems = 0;
                return;
            }
            // no scrolling while a wall, stair or crenel is being dragged out
            if ((DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_WALL
                    || DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_WOODWALL
                    || DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_STAIR
                    || DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_CRENAL)
                && DAT_MouseState.leftClickState) {
                return;
            }
            if (DAT_MouseState.selectionBoxState != 0) {
                return;
            }
            if (DAT_GameCore.isBinkVideoPlaying) {
                DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                return;
            }
            if (DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying) {
                return;
            }
            DAT_00ed31d0 = 200;
            DAT_MinimapViewState.scrollViewportToMinimapClick();
        }

    }
}
}
