#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Rendering::Enums::RenderTarget;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // The argument temporaries mirror the original's evaluation order: written inline in the calls,
    // the positions are loaded after the text lookup and the match drops (measured).
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043B180
    // FUNCTION: STRONGHOLDCRUSADER 0x0043AF40
    void BuildingMenus::RenderBuildingMenu_Inn()
    {
        int buildingIDOrAleCoverage = DAT_BuildingsState.menuSelectedBuildingID;
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSizeOrBlendStrength = 16;
        BGR24 color = 0;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int yOrBonus = DAT_MenuHandlerState.y + 467;
        int xOrFontSize = DAT_MenuHandlerState.x + 25;
        // "Inn"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 0), xOrFontSize,
            yOrBonus, alignment, color, fontSizeOrBlendStrength, keepOffsetX, blendStrength);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        DAT_TextureRenderCoreObject.renderGM(
            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 169, DAT_MenuHandlerState.x + 180, DAT_MenuHandlerState.y + 465);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            (int)DAT_BuildingsState.buildings[buildingIDOrAleCoverage].flagonsOfAleOrCheeseOrReleaseDogs / 160,
            DAT_MenuHandlerState.x + 200, (int)(DAT_MenuHandlerState.y + 471), OpenSHC::Text::TTA_LEFT, 0, 18, FALSE,
            0);
        blendStrength = 0;
        keepOffsetX = TRUE;
        fontSizeOrBlendStrength = 18;
        color = 0;
        alignment = OpenSHC::Text::TTA_LEFT;
        yOrBonus = DAT_MenuHandlerState.y + 471;
        xOrFontSize = DAT_MenuHandlerState.x + 220;
        // "Flagons of ale"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 3), xOrFontSize,
            yOrBonus, alignment, color, fontSizeOrBlendStrength, keepOffsetX, blendStrength);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            (int)DAT_BuildingsState.buildings[buildingIDOrAleCoverage].flagonsOfAleOrCheeseOrReleaseDogs,
            DAT_MenuHandlerState.x + 224, DAT_MenuHandlerState.y + 471, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        fontSizeOrBlendStrength = 0;
        keepOffsetX = FALSE;
        xOrFontSize = 18;
        color = 0;
        alignment = OpenSHC::Text::TTA_LEFT;
        buildingIDOrAleCoverage = DAT_MenuHandlerState.y + 489;
        yOrBonus = DAT_MenuHandlerState.x + 180;
        // "Working Inns"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 7), yOrBonus,
            buildingIDOrAleCoverage, alignment, color, xOrFontSize, keepOffsetX, fontSizeOrBlendStrength);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].workingInnsCount,
            DAT_MenuHandlerState.x + 184, DAT_MenuHandlerState.y + 489, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            "(", DAT_MenuHandlerState.x + 194, DAT_MenuHandlerState.y + 489, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].countInns,
            DAT_MenuHandlerState.x + 196, DAT_MenuHandlerState.y + 489, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            ")", DAT_MenuHandlerState.x + 198, DAT_MenuHandlerState.y + 489, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        buildingIDOrAleCoverage = DAT_GameState.computeAleCoverage(DAT_GameSynchronyState.currentPlayerSlotID);
        blendStrength = 0;
        keepOffsetX = FALSE;
        fontSizeOrBlendStrength = 18;
        color = 0;
        alignment = OpenSHC::Text::TTA_LEFT;
        yOrBonus = DAT_MenuHandlerState.y + 507;
        xOrFontSize = DAT_MenuHandlerState.x + 180;
        // "Population coverage"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 5), xOrFontSize,
            yOrBonus, alignment, color, fontSizeOrBlendStrength, keepOffsetX, blendStrength);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(buildingIDOrAleCoverage, DAT_MenuHandlerState.x + 184,
            DAT_MenuHandlerState.y + 507, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            "%", DAT_MenuHandlerState.x + 186, DAT_MenuHandlerState.y + 507, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        if (buildingIDOrAleCoverage < 25) {
            yOrBonus = 0;
        } else if (buildingIDOrAleCoverage < 50) {
            yOrBonus = 50;
        } else if (buildingIDOrAleCoverage < 75) {
            yOrBonus = 100;
        } else if (buildingIDOrAleCoverage < 100) {
            yOrBonus = 150;
        } else {
            yOrBonus = 200;
        }
        OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage(
            DAT_TextManagerObject.currentXOffset + 214 + DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 507, yOrBonus,
            TRUE);
        if (buildingIDOrAleCoverage < 25) {
            buildingIDOrAleCoverage = 25;
        } else if (buildingIDOrAleCoverage < 50) {
            buildingIDOrAleCoverage = 50;
        } else if (buildingIDOrAleCoverage < 75) {
            buildingIDOrAleCoverage = 75;
        } else if (buildingIDOrAleCoverage < 100) {
            buildingIDOrAleCoverage = 100;
        } else {
            fontSizeOrBlendStrength = 0;
            keepOffsetX = FALSE;
            xOrFontSize = 18;
            color = 0;
            alignment = OpenSHC::Text::TTA_LEFT;
            buildingIDOrAleCoverage = DAT_MenuHandlerState.y + 525;
            yOrBonus = DAT_MenuHandlerState.x + 180;
            // "Maximum bonus achieved"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 8), yOrBonus,
                buildingIDOrAleCoverage, alignment, color, xOrFontSize, keepOffsetX, fontSizeOrBlendStrength);
            return;
        }
        blendStrength = 0;
        keepOffsetX = FALSE;
        fontSizeOrBlendStrength = 18;
        color = 0;
        alignment = OpenSHC::Text::TTA_LEFT;
        yOrBonus = DAT_MenuHandlerState.y + 525;
        xOrFontSize = DAT_MenuHandlerState.x + 180;
        // "Next level at"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_IN_INN, 6), xOrFontSize,
            yOrBonus, alignment, color, fontSizeOrBlendStrength, keepOffsetX, blendStrength);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(buildingIDOrAleCoverage, DAT_MenuHandlerState.x + 184,
            DAT_MenuHandlerState.y + 525, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            "%", DAT_MenuHandlerState.x + 186, DAT_MenuHandlerState.y + 525, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
    }

}
}
