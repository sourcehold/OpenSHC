#include "../InGameMenu.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00438DA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00438B60
        void InGameMenu::MenuItemActionHandler_InGameMenu_RightDragCameraGestures(int unused)
        {
            DAT_MouseState.rightDragAction = 0;
            if (!DAT_ViewportRenderState.viewportState.isMouseInViewport) {
                return;
            }
            if (!DAT_MouseState.rightClickStart
                || (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                    && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                        || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD))) {
                if (DAT_MouseState.rightClickState && DAT_MouseState.previewEnabled) {
                    DAT_MouseState.updateRightDragCameraControl();
                    return;
                }
            } else if (DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_NULL) {
                DAT_MouseState.storeXYAndResetMouseState();
                DAT_MouseState.previewEnabled = 1;
                DAT_GameSynchronyState.editorPlacementPlayerID = 1;
                return;
            }
            DAT_MouseState.previewEnabled = 0;
        }

    }
}
}
