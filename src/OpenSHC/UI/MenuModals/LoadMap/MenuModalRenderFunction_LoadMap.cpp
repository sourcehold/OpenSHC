#include "../LoadMap.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00494370
        // FUNCTION: STRONGHOLDCRUSADER 0x00494210
        void LoadMap::MenuModalRenderFunction_LoadMap(int x, int y, int width, int height)
        {
            // "Load"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 2, x, y, 304, height);
            int rightColumnX = x + 670;
            int y1 = y + 34;
            int y2 = y + 375;
            int x2 = rightColumnX + 1;
            int x1 = x + 309;
            DAT_PencilRenderCore.drawLine(x1, y1 - 1, x2, y1 - 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y2 + 1, x2, y2 + 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y1 + 20, x2, y1 + 20, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y1, x1, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x2, y1, x2, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(
                rightColumnX - 20, y1, rightColumnX - 20, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(
                rightColumnX - 19, y2 - 20, rightColumnX, y2 - 20, COL_VERY_SOFT_YELLOW.shortValue);
            OpenSHC::UI::MenuModals::LoadMap::ReadSelectedFileHeaderForPreview();
            DAT_MinimapViewState.renderMinimapPreview(x + 55, y + 95);
            DAT_MenuHandlerState.currentMenu->tooltipState = 0;
            if (DAT_MenuTextInputState.fileListContext == 1) {
                DAT_MenuTextInputState.savedListSelection1 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex;
                DAT_MenuTextInputState.savedListOffset1 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                DAT_MenuTextInputState.savedListSortOrder1 = DAT_MenuTextInputState.fileListSortOrder;
            }
            if (DAT_MenuTextInputState.fileListContext == 2) {
                DAT_MenuTextInputState.savedListSelection3 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex;
                DAT_MenuTextInputState.savedListOffset3 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                DAT_MenuTextInputState.savedListSortOrder3 = DAT_MenuTextInputState.fileListSortOrder;
            }
            if (DAT_MenuTextInputState.fileListContext == 3) {
                DAT_MenuTextInputState.savedListSelection2 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex;
                DAT_MenuTextInputState.savedListOffset2 = DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                DAT_MenuTextInputState.savedListSortOrder2 = DAT_MenuTextInputState.fileListSortOrder;
            }
        }

    }
}
}
