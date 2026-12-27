#include "../UnusedSelectRandomNumberOfEnemies.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042B9B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042B960
        void UnusedSelectRandomNumberOfEnemies::MenuView_UnusedSelectRandomNumberOfEnemies_DoEveryFrame()
        {
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(DAT_WindowAndDirectDraw.mainMenuBorderWidth + 100,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100, 600, 400);
            int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 200;
            int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            // "How many opponents can you handle!"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_NEW_TEXT, 1), titleX,
                titleY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
            int const textY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 400;
            int const textX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 200;
            // "This will create some random opponents for you. You can   still change opponent types afterwards."
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_NEW_TEXT, 2), textX, textY,
                400, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
        }

    }
}
}
