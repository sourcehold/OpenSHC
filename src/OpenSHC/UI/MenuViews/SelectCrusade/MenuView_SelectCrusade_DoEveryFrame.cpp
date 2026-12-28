#include "../SelectCrusade.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_HighlightedSkirmishType.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042BC20
        // FUNCTION: STRONGHOLDCRUSADER 0x0042BBF0
        void SelectCrusade::MenuView_SelectCrusade_DoEveryFrame()
        {
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(DAT_WindowAndDirectDraw.mainMenuBorderWidth + 88,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100, 624, 400);
            DAT_PencilRenderCore.drawHeaderBanner(DAT_WindowAndDirectDraw.mainMenuBorderWidth + 88,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100, 624, 400);
            int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 130;
            int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
#ifdef OPENSHC_EXTREME
            // Crusader Extreme's title is a text of its own
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 26),
                titleX, titleY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
#else
            // "Choose type of Crusader game"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 0), titleX,
                titleY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
#endif
            if (DAT_HighlightedSkirmishType == 1) {
                int const nameY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 400;
                int const nameX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Crusader 'First Edition' Trail"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 1),
                    nameX, nameY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                int const descriptionY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 440;
                int const descriptionX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Fight through 50 linked Crusader games"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 2),
                    descriptionX, descriptionY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                    FALSE, 0);
            }
            if (DAT_HighlightedSkirmishType == 2) {
                int const nameY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 400;
                int const nameX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Custom Game"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 3),
                    nameX, nameY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                int const descriptionY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 440;
                int const descriptionX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
#ifdef OPENSHC_EXTREME
                // Crusader Extreme describes the custom game with a text of its own
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 25),
                    descriptionX, descriptionY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                    FALSE, 0);
#else
                // "Customize your own Crusader game."
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 4),
                    descriptionX, descriptionY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                    FALSE, 0);
#endif
            }
            if (DAT_HighlightedSkirmishType == 3) {
                int const nameY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 400;
                int const nameX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Crusader 'Warchest' Trail"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 21),
                    nameX, nameY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                int const descriptionY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 440;
                int const descriptionX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Fight through 30 linked Crusader games"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 22),
                    descriptionX, descriptionY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                    FALSE, 0);
            }
            if (DAT_HighlightedSkirmishType == 4) {
                int const nameY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 400;
                int const nameX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Crusader Extreme Trail"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 23),
                    nameX, nameY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                int const descriptionY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 440;
                int const descriptionX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Fight through 20 linked Extreme games"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 24),
                    descriptionX, descriptionY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                    FALSE, 0);
            }
        }

    }
}
}
