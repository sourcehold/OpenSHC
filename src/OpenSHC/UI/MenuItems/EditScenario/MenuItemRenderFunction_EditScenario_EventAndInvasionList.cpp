#include "../EditScenario.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // A group text, fetched and drawn: inlined, its coordinates and index are values of their own, read last to
        // first
        inline static void renderGroupText(OpenSHC::DE::SHCDE::eTextSections section, int index, int x, int y,
            int alignment, unsigned int color, int fontSize, BOOL keepOffsetX, int blendStrength)
        {
            DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(section, index),
                x, y, alignment, color, fontSize, keepOffsetX, blendStrength);
        }

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004B9320
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004B9320
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8BF0
        void EditScenario::MenuItemRenderFunction_EditScenario_EventAndInvasionList(int row)
        {
            if (DAT_MapPropertiesState.eventListSelection >= DAT_MapPropertiesState.eventsCount) {
                DAT_MapPropertiesState.eventListSelection = DAT_MapPropertiesState.eventsCount - 1;
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawTableCellBackground(row == DAT_MapPropertiesState.eventListSelection, row, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            // the event index is re-read after every call (an eventID local: quick_diff 0.9831 -> 0.6609)
            if (DAT_MapPropertiesState.eventListScrollOffset + row >= DAT_MapPropertiesState.eventsCount) {
                return;
            }
            // set in each branch (a default overridden: reccmp 100.0% -> 99.3%)
            uint color;
            if (row == DAT_MapPropertiesState.eventListSelection || DAT_ButtonCurrentlyInteracting) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
            }
#ifdef OPENSHC_CJK
            // the CJK versions write the year before the month, and move the rest of the row 25 pixels right
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row].header.year,
                DAT_ButtonX + 8, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                FALSE, 0);
            renderGroupText(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row].header.month,
                DAT_ButtonX + 54, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                FALSE, 0);
            DAT_ButtonX += 25;
#else
            // the month in a local first (in the call: quick_diff 0.9831 -> 0.9155)
            int const month = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                                  .header.month;
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month),
                DAT_ButtonX + 8, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row].header.year,
                DAT_ButtonX + 40, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                FALSE, 0);
#endif
            // "Month(s)" in each case, merged by MSVC (a flag and one if after the switch: quick_diff 0.9831 -> 0.7973)
            switch (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                    .header.tl_type) {
            case 1: {
                // an invasion: "Invasion", its unit count and, if it repeats, "(x<months> Month(s))"
                // "Invasion"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 46),
                    DAT_ButtonX + 80, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.invasion.totalUnitCount,
                    DAT_ButtonX + 250, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.invasion.repeatMonths
                    == 0) {
                    return;
                }
                // "(x"
                DAT_TextManagerObject.renderTextToScreen(
                    S__X_005AA7F4, DAT_ButtonX + 340, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.invasion.repeatMonths,
                    DAT_ButtonX + 340, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE, 0);
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.invasion.repeatMonths
                    == 1) {
                    // "Month"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 210,
                        DAT_ButtonX + 346, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE);
                } else {
#ifdef OPENSHC_CJK
                months:
#endif
                    // "Months"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 211,
                        DAT_ButtonX + 346, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE);
                }
                break;
            }
            case 3: {
                // an event: its name and, if it repeats, "(<repeatMonths>x<repeat> Month(s))"
                // the event names start at 128 in the scenario texts, with 21 other texts after the 28th
                int textIndex
                    = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                          .data.scenario.scenarioEventType
                    + 128;
                if (textIndex > 155) {
                    textIndex += 21;
                }
                // y then x for the name (in the call: quick_diff 0.9831 -> 0.9696)
                int const nameY = DAT_ButtonY + 4;
                int const nameX = DAT_ButtonX + 80;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SCENARIO, textIndex),
                    nameX, nameY, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.scenario.repeat
                    == 0) {
                    return;
                }
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.scenario.repeatMonths
                    == 1) {
                    return;
                }
                // "("
                DAT_TextManagerObject.renderTextToScreen(S_BRACE_CLOSE_005A2778, DAT_ButtonX + 340, DAT_ButtonY + 4,
                    OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
                // 10 shows no number
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.scenario.repeatMonths
                    != 10) {
                    DAT_TextManagerObject.renderNumberToScreen(
                        DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                            .data.scenario.repeatMonths,
                        DAT_ButtonX + 340, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE);
                }
                // "x"
                DAT_TextManagerObject.renderTextToScreen(
                    S_X_005AA7F8, DAT_ButtonX + 340, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.scenario.repeat,
                    DAT_ButtonX + 340, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE, 0);
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.eventListScrollOffset + row]
                        .data.scenario.repeat
                    == 1) {
                    // "Month"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 210,
                        DAT_ButtonX + 346, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE);
                } else {
#ifdef OPENSHC_CJK
                    // Match-driven: one "Months" call for both cases, behind the invasion's code
                    goto months;
#else
                    // "Months"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 211,
                        DAT_ButtonX + 346, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE);
#endif
                }
                break;
            }
            default:
                return;
            }
            // ")"
            DAT_TextManagerObject.renderTextToScreen(
                S_BRACE_OPEN_005A2774, DAT_ButtonX + 346, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, TRUE, 0);
        }

    }
}
}
