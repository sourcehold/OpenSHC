#include "../MissionSelect.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426CC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004268C0
        void MissionSelect::MenuView_MissionSelect_DoEveryFrame()
        {
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            int const y1 = DAT_MenuHandlerState.y + 190;
            int const x2 = DAT_MenuHandlerState.x + 570;
            int const x1 = DAT_MenuHandlerState.x + 229;
            int const y2 = DAT_MenuHandlerState.y + 289;
            DAT_PencilRenderCore.drawLine(x1, y1 - 1, x2, y1 - 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y2 + 1, x2, y2 + 1, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x1, y1, x1, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawLine(x2, y1, x2, y2, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Mission"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 15,
                DAT_MenuHandlerState.x + 184, DAT_MenuHandlerState.y + 100, 432, 50);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
