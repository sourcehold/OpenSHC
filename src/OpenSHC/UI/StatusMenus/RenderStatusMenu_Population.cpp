#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043F8E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0043F6A0
    void StatusMenus::RenderStatusMenu_Population()
    {
        // top first, then the player and x (with the player first, the match is lost)
        int const top = DAT_MenuHandlerState.y + 447;
        int const player = DAT_GameSynchronyState.currentPlayerSlotID;
        int const x = DAT_MenuHandlerState.x;
        // the graph shows the last 300 months
        int months = DAT_GameState.mapAndTime.populationIndex;
        if (300 < DAT_GameState.mapAndTime.populationIndex) {
            months = 300;
        }
        DAT_TextureRenderCoreObject.renderLoadedGfx(1, x + 14, DAT_MenuHandlerState.y + 489);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // y then x for the title, in locals (in the call, or with x first, the match is lost)
        int const titleY = DAT_MenuHandlerState.y + 467;
        int const titleX = DAT_MenuHandlerState.x + 25;
        // "Population"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 3), titleX,
            titleY, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        // the frame, three pixels thick; each line is its own call (as for loops, the match is lost)
        int const bottom = top + 126;
        int const right = x + 493;
        DAT_PencilRenderCore.drawLine(x + 188, bottom, right, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 188, top + 127, right, top + 127, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 188, top + 128, right, top + 128, COL_BLACK.shortValue);
        int const graphTop = top + 50;
        // the left side, from the inside out (a for loop loses the match)
        DAT_PencilRenderCore.drawLine(x + 190, graphTop, x + 190, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 189, graphTop, x + 189, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 188, graphTop, x + 188, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 491, graphTop, x + 491, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(x + 492, graphTop, x + 492, bottom, COL_BLACK.shortValue);
        DAT_PencilRenderCore.drawLine(right, graphTop, right, bottom, COL_BLACK.shortValue);
        // "Years"
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 13), x + 340,
            top + 142, OpenSHC::Text::TTA_CENTER, 0, 19, FALSE, 0);
        // the vertical scale: 50 people per 75 pixels, doubled until the highest population fits
        int highest = 0;
        for (int month = 0; month < months; ++month) {
            if (DAT_GameState.mapAndTime.playerPopulationStatistics[player][month] > highest) {
                highest = DAT_GameState.mapAndTime.playerPopulationStatistics[player][month];
            }
        }
        int scale;
        if (highest <= 50) {
            scale = 1;
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                50, x + 172, top + 45, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        } else {
            if (highest <= 100) {
                scale = 2;
            } else if (highest <= 200) {
                scale = 4;
            } else if (highest <= 400) {
                scale = 8;
            } else if (highest <= 800) {
                scale = 16;
            } else {
                scale = 32;
            }
            if (scale == 32) {
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    1600, x + 156, top + 45, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
            } else {
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    scale * 50, x + 164, top + 45, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
            }
        }
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            0, x + 180, top + 120, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        // a year label every five years; the years count by themselves (label * 5 in the sum loses the match)
        for (int label = 0, years = 0; label <= 5; ++label, years += 5) {
            // the first year shown is at least 0, through max() (an if loses the match)
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                max(0, (DAT_GameState.mapAndTime.populationIndex - 300) / 12) + years, label * 1475 / 25 + 190 + x,
                top + 130, OpenSHC::Text::TTA_LEFT, 0, 19, FALSE, 0);
        }
        // one bar per month
        if (months <= 300) {
            for (int month = 0; month < months; ++month) {
                short const population = DAT_GameState.mapAndTime.playerPopulationStatistics[player][month];
                if (population > 0) {
                    int const height = population * 75 / (scale * 50);
                    if (height >= 1) {
                        DAT_TextureRenderCoreObject.setRenderingRect(0, 0, DAT_WindowAndDirectDraw.resolutionX, bottom);
                        DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0, x + 191 + month, top - height + 126);
                    }
                }
            }
        }
        DAT_TextureRenderCoreObject.setRenderingRectToGameResolution();
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
