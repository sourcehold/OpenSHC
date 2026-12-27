#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043F530
    // FUNCTION: STRONGHOLDCRUSADER 0x0043F2F0
    void StatusMenus::RenderStatusMenu_FearFactor()
    {
        int const top = DAT_MenuHandlerState.y + 447;
        int const x = DAT_MenuHandlerState.x;
        // longer translations get 20 more pixels for the descriptions
        int languageOffset = 0;
        if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_ENGLISH
            && DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_AMERICAN) {
            languageOffset = -20;
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // "Fear Factor"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 2), x + 25,
            top + 20, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        // the good and the bad things the player has built
        DAT_TextureRenderCoreObject.renderLoadedGfx(0, x + 100, top + 50);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodStuffCount, x + 128,
            top + 118, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        DAT_TextureRenderCoreObject.renderLoadedGfx(1, x + 180, top + 50);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].badStuffCount, x + 208, top + 118,
            OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        // languageOffset + x + 280 is written out at each use: the original evaluates it after the y argument.
        // "Popularity Effect:"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 18),
            languageOffset + x + 280, top + 25, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        int const fearFactor
            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel;
        // both signs compute the effect in their own branch, as the original does
        int effect;
        if (fearFactor >= 1) {
            effect = fearFactor * 25;
        } else if (fearFactor <= -1) {
            effect = fearFactor * 25;
        } else {
            effect = 0;
        }
        OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage(
            DAT_TextManagerObject.currentXOffset + languageOffset + x + 300, top + 25, effect, FALSE);
        // the original reads the level again here
        int const level = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel;
        if (level >= 5) {
            // the top level reached
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 25),
                languageOffset + x + 280, top + 45, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        } else if (level <= -5) {
            // the bottom level reached
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 24),
                languageOffset + x + 280, top + 45, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        } else {
            int const good = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].goodStuffCount;
            int const bad = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].badStuffCount;
            if (bad < good) {
                // "Good things for next level:"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 27),
                    languageOffset + x + 280, top + 45, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].objectsLeftUntilNextLevel,
                    languageOffset + x + 285, top + 45, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF,
                    0, 18, TRUE, 0);
            } else if (bad > good) {
                // "Bad things for next level:"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 26,
                    languageOffset + x + 280, top + 45, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].objectsLeftUntilNextLevel,
                    languageOffset + x + 285, top + 45, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF,
                    0, 18, TRUE, 0);
            }
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel == 0) {
            // "No effect on population."
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 10),
                languageOffset + x + 280, top + 75, 250, 0, 18, 0);
        }
        if (0 < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel) {
            // "People are happier, but idler."
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 11),
                languageOffset + x + 280, top + 75, 250, 0, 18, 0);
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel < 0) {
            // "People are less happy, but more efficient."
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 12),
                languageOffset + x + 280, top + 75, 250, 0, 18, 0);
        }
        // "Efficiency %:"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 19),
            languageOffset + x + 280, top + 125, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberWithShadow(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorProductivity,
            languageOffset + x + 285, top + 126, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 18,
            TRUE, 0);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
