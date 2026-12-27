#include "../MapEditorProperties.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042EBF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042EBC0
        void MapEditorProperties::MenuItemRenderFunction_MapEditorProperties_MapDescriptionBox(int unused)
        {
            if (DAT_GameCore.U2_mapType_singleOrMulti == 0
                || DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            int const x = DAT_ButtonX;
            // top before right, as the original computes them
            int const top = DAT_ButtonY + 4;
            int const right = DAT_ButtonW + 24 + x;
            int const bottom = DAT_ButtonH - 6 + DAT_ButtonY;
            int const divider = right - 20;
            DAT_PencilRenderCore.dimBox(x, top, divider, bottom);
            int const sideTop = bottom - 35;
            DAT_PencilRenderCore.dimBox(right - 19, sideTop, right, bottom);
            // the lines work from top, as the original does, not from the button's y
            int const lineTop = top - 1;
            // x - 1 at each use, as the original computes it each time
            DAT_PencilRenderCore.drawLine(x - 1, lineTop, right + 1, lineTop, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x - 1, bottom + 1, right + 1, bottom + 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x - 1, top, x - 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(right + 1, top, right + 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(divider, top, divider, sideTop, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(divider, top + 20, right, top + 20, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(divider, bottom - 55, right, bottom - 55, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(divider, sideTop, right, sideTop, COL_VERY_SOFT_YELLOW.shortValue);
            if (!DAT_GameCore.mapLoadedForEditor) {
                return;
            }
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRange(
                DAT_ButtonY + 7, DAT_ButtonH - 42 + DAT_ButtonY);
            if (!DAT_GameCore.descriptionUseStringTable) {
                DAT_TextManagerObject.renderMultilineText(DAT_GameCore.temporaryTextBufferOfSize1000, DAT_ButtonX + 5,
                    DAT_ButtonY - DAT_00b960f4 + 11, 360, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, 0);
                DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
                return;
            }
            if (DAT_GameCore.descriptionStringTableIndex != 0) {
                DAT_TextManagerObject.renderMultilineTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MAP_NAMES,
                    DAT_GameCore.descriptionStringTableIndex, DAT_ButtonX + 5, DAT_ButtonY - DAT_00b960f4 + 11, 360,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 19);
            }
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
        }

    }
}
}
