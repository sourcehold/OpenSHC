#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E6860
    // FUNCTION: STRONGHOLDCRUSADER 0x004E64D0
    void ViewportRenderState::renderDebugDataMousePointing(int x, int y, int width, int height)
    {
        char text[200];

        int textX = x + 2;

        OpenSHC::OS::_sprintf(text, S_MOUSE_ATOM_REF___D_005AB8A4, this->viewportState.mouseAtomRefFloorTile);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);

        OpenSHC::OS::_sprintf(text, S_MOUSE__X_D__Y_D__OFF_D_005AB88C, DAT_ViewportRenderState.viewportState.mouseX,
            DAT_ViewportRenderState.viewportState.mouseY, DAT_ViewportRenderState.viewportState.mouseFlatTile);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y + 16, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);

        OpenSHC::OS::_sprintf(text, S_TILE_CENTRE__X_D_Y_D_005AB874, DAT_ViewportRenderState.viewportState.tileCenterX,
            DAT_ViewportRenderState.viewportState.tileCenterY);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y + 32, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);

        OpenSHC::OS::_sprintf(text, S_CHIMP___D_STRUCT___D_FLY___D_005AB854, this->viewportState.mouseRayUnitID,
            this->viewportState.mouseRayBuildingID, this->viewportState.mouseRayEntityID);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y + 64, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);

        OpenSHC::OS::_sprintf(text, S_LOGIC_LAYER___X__X_005AB840,
            DAT_TileMapState.LogicLayer[this->viewportState.mouseAtomRefFloorTile],
            DAT_TileMapState.LogicLayer[this->viewportState.mouseFlatTile]);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y + 80, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);

        OpenSHC::OS::_sprintf(text, S_LOGIC2_LAYER___X__X_005AB828,
            DAT_TileMapState.Logic2Layer[this->viewportState.mouseAtomRefFloorTile],
            DAT_TileMapState.Logic2Layer[this->viewportState.mouseFlatTile]);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX + 20, y + 80, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, TRUE, 0);

        OpenSHC::OS::_sprintf(text, S_DAMAGE_LAYER___D__D_005AB810,
            DAT_TileMapState.DamageLayer[this->viewportState.mouseAtomRefFloorTile],
            DAT_TileMapState.DamageLayer[this->viewportState.mouseFlatTile]);
        DAT_TextManagerObject.renderTextToScreen(
            text, textX, y + 96, OpenSHC::Text::TTA_LEFT, Colors::COL_FFFFFF, 18, FALSE, 0);
    }

}
}
