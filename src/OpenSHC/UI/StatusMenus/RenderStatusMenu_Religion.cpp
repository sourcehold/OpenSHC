#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b98448.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440050
    // FUNCTION: STRONGHOLDCRUSADER 0x0043FE10
    void StatusMenus::RenderStatusMenu_Religion()
    {
        int const y = DAT_MenuHandlerState.y + 432;
        int const x = DAT_MenuHandlerState.x;
        ++DAT_00b98448;
        if (40 < DAT_00b98448) {
            DAT_00b98448 = 0;
        }
        DAT_TextureRenderCoreObject.renderLoadedGfx(1, DAT_MenuHandlerState.x + 14, DAT_MenuHandlerState.y + 489);
        // the title position is computed before the draw-buffer store, as the original orders it
        int const titleY = DAT_MenuHandlerState.y + 467;
        int const titleX = DAT_MenuHandlerState.x + 25;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // "Religion"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 8), titleX,
            titleY, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        DAT_TextureRenderCoreObject.renderLoadedGfx(0, x + 120, y + 50);
        // "Total priests"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 22), x + 220,
            y + 38, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].priestCount, x + 226, y + 38,
            OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        // "Blessed People %"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 17), x + 220,
            y + 60, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].blessedPeoplePercentage, x + 225,
            y + 60, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        // "Popularity Effect:"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 18), x + 220,
            y + 82, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        int const blessed
            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].blessedPeoplePercentage;
        int effect;
        if (blessed <= 24) {
            effect = 0;
        } else if (blessed <= 49) {
            effect = 50;
        } else if (blessed <= 74) {
            effect = 100;
        } else if (blessed <= 94) {
            effect = 150;
        } else {
            effect = 200;
        }
        OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage(
            DAT_TextManagerObject.currentXOffset + 240 + x, y + 82, effect, TRUE);
        int const blessedNow
            = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].blessedPeoplePercentage;
        int nextLevel;
        if (blessedNow <= 24) {
            nextLevel = 25;
        } else if (blessedNow <= 49) {
            nextLevel = 50;
        } else if (blessedNow <= 74) {
            nextLevel = 75;
            // the same threshold as <= 94 above; the original compares it this way here
        } else if (blessedNow < 95) {
            nextLevel = 100;
        } else {
            nextLevel = 0;
        }
        if (nextLevel != 0) {
            // "Next level at"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 28),
                x + 220, y + 104, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                nextLevel, x + 225, y + 104, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                // "%"
                s_percentage_005a2770, x + 226, y + 104, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        } else {
            // "Max bonus achieved."
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 29),
                x + 220, y + 104, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        }
        // church and cathedral bonus
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].cathedralCount != 0
            && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].churchCount != 0) {
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 32),
                x + 220, y + 140, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        } else if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].cathedralCount != 0) {
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 20),
                x + 220, y + 140, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        } else if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].churchCount != 0) {
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 21),
                x + 220, y + 140, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
        }
        int bonus = 0;
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].churchCount != 0) {
            bonus = 25;
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].cathedralCount != 0) {
            bonus += 50;
        }
        if (bonus != 0) {
            OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage(
                DAT_TextManagerObject.currentXOffset + 250 + x, y + 140, bonus, TRUE);
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
