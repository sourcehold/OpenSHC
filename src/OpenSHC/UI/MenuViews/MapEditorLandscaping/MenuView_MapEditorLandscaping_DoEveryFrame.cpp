#include "../MapEditorLandscaping.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00431470
        // FUNCTION: STRONGHOLDCRUSADER 0x004313C0
        void MapEditorLandscaping::MenuView_MapEditorLandscaping_DoEveryFrame()
        {
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD) {
                return;
            }
            if (DAT_MinimapViewState.field_0xc == 0) {
                DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
            }
            if (DAT_WindowAndDirectDraw.menuOverlayBltMode == 2) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_PANELS, 3, DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 434);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }
            DAT_MinimapViewState.needsRedraw = TRUE;
            DAT_MinimapViewState.renderMinimapLandscaping(
                DAT_MenuHandlerState.x + 664, DAT_MenuHandlerState.y + 464, 128, 128);
        }

    }
}
}
