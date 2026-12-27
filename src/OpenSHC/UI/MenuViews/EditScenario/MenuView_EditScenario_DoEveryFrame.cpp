#include "../EditScenario.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B81F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8080
        void EditScenario::MenuView_EditScenario_DoEveryFrame()
        {
            // the background, centred
            DAT_TextureRenderCoreObject.gfxRenderTarget_0x8 = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                // "Scenario Editor"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_SCENARIO, 2, DAT_MenuHandlerState.x, DAT_MenuHandlerState.y, 800, 60);
                // the map surface, set before the corners are worked out (after them: quick_diff 0.9920 -> 0.9840)
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // the list box: dimmed and framed in yellow, with a 20 pixel strip on its right for the scroll buttons
                int const left = DAT_MenuHandlerState.x + 270;
                int const top = DAT_MenuHandlerState.y + 90;
                int const right = DAT_MenuHandlerState.x + 770;
                int const bottom = DAT_MenuHandlerState.y + 489;
                DAT_PencilRenderCore.dimBox(left, top, right - 20, bottom);
                int const frameRight = right + 1;
                int const frameLeft = left - 1;
                DAT_PencilRenderCore.drawLine(frameLeft, top - 1, frameRight, top - 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    frameLeft, bottom + 1, frameRight, bottom + 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    right - 20, top + 20, frameRight, top + 20, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(frameLeft, top, frameLeft, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(frameRight, top, frameRight, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(right - 20, top, right - 20, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    right - 19, bottom - 20, right, bottom - 20, COL_VERY_SOFT_YELLOW.shortValue);
            }
        }

    }
}
}
