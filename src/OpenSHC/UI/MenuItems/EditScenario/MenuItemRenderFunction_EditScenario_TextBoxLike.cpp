#include "../EditScenario.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BF340
        // FUNCTION: STRONGHOLDCRUSADER 0x004BF1D0
        void EditScenario::MenuItemRenderFunction_EditScenario_TextBoxLike(int box)
        {
            if (box == 7
                && DAT_MissionAestheticsDefinedData.EventConditionMaxValue[DAT_MapPropertiesState.invasionTroopIndex]
                    == 0) {
                return;
            }
            int const cursorOffset = DAT_UserTextHandlerState.getTextWidthUntilCurrentCursor();
            DAT_ButtonCurrentlyInteracting = FALSE;
            AlphaAndButtonSurfaceObj.renderBasicButton(-1, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            // each case renders its own text (one call after the switch: quick_diff 0.9606 -> 0.9356)
            switch (box) {
            // boxes 0 to 7 show a text slot, with the cursor while it is typed into
            case 0: {
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_UNKNOWN_15) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 4 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 5 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                }
                // y, x and the text first (in the call: quick_diff 0.9606 -> 0.8724; the text in it: 0.8459)
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 6;
                TCHAR* const text = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_UNKNOWN_15);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 1: {
#ifdef OPENSHC_LOCALIZED
                // the language versions draw the year boxes 5 pixels further left
                DAT_ButtonX -= 5;
#endif
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_SCENARIO_START_YEAR) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 8 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 9 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                }
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 10;
                TCHAR* const text
                    = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_START_YEAR);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 2: {
#ifdef OPENSHC_LOCALIZED
                // the language versions draw the year boxes 5 pixels further left
                DAT_ButtonX -= 5;
#endif
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_SCENARIO_EVENT_YEAR) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 8 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 9 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                }
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 10;
                TCHAR* const text
                    = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_EVENT_YEAR);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 3: {
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_SCENARIO_VALUE) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 9 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 10 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                    // the typed value goes to the starting good, unit or popularity being edited
                    if (DAT_MapPropertiesState.indexStored < 20) {
                        DAT_MapPropertiesState.SEC_StartingResources[DAT_MissionAestheticsDefinedData
                                .editorResourceRowTypes[DAT_MapPropertiesState.indexStored]]
                            = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE));
                    } else if (DAT_MapPropertiesState.indexStored < 30) {
                        DAT_MapPropertiesState.SEC_SiegeInformation[DAT_MapPropertiesState.indexStored - 20]
                            = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE));
                        int const unitPoints = DAT_MapPropertiesState.sumUnitPoints();
                        // the starting units may cost 500 points at most
                        if (unitPoints > 500) {
                            DAT_MapPropertiesState.SEC_SiegeInformation[DAT_MapPropertiesState.indexStored - 20]
                                += 500 - unitPoints;
                        }
                    } else if (DAT_MapPropertiesState.indexStored == 30) {
                        DAT_MapPropertiesState.SEC_StartingPopularity
                            = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE));
                    }
                }
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 11;
                TCHAR* const text = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 6: {
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_UNKNOWN_14) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 4 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 5 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                }
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 6;
                TCHAR* const text = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_UNKNOWN_14);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 7: {
                if (DAT_UserTextHandlerState.textArrayIndex == OpenSHC::Text::TAIT_SCENARIO_VALUE) {
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX + 9 + cursorOffset, DAT_ButtonY + 2,
                        DAT_ButtonX + 10 + cursorOffset, DAT_ButtonY + DAT_ButtonH - 4, COL_DARK_LIME.shortValue);
                    // the typed value, in the condition's unit
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.conditions[DAT_MapPropertiesState.invasionTroopIndex]
                        .value = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE))
                        / DAT_MissionAestheticsDefinedData
                              .EventConditionValueScale[DAT_MapPropertiesState.invasionTroopIndex];
                }
                int const textY = DAT_ButtonY + 6;
                int const textX = DAT_ButtonX + 11;
                TCHAR* const text = DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_VALUE);
                DAT_TextManagerObject.renderTextToScreen(
                    text, textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            // 100 to 102 show a total under a "Total Troops" label
            case 100: {
                // "Total Troops"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 16,
                    DAT_ButtonW / 2 - 20 + DAT_ButtonX, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE);
                int const unitPoints = DAT_MapPropertiesState.sumUnitPoints();
                DAT_TextManagerObject.renderNumberToScreenWithBlend(unitPoints, DAT_ButtonW / 2 - 10 + DAT_ButtonX,
                    DAT_ButtonY + 6, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, TRUE, 0);
                break;
            }
            case 101: {
                // "Total Troops"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 16,
                    DAT_ButtonX + 20, DAT_ButtonY + 6, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB,
                    18, FALSE);
                int const unitCount = DAT_MapPropertiesState.sumUnitCounts();
                DAT_TextManagerObject.renderNumberToScreenWithBlend(unitCount, DAT_ButtonW - 10 + DAT_ButtonX,
                    DAT_ButtonY + 6, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            case 102: {
                // "Total Troops"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 16,
                    DAT_ButtonX + 20, DAT_ButtonY + 6, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB,
                    18, FALSE);
                int const invasionUnitCount = DAT_MapPropertiesState.sumInvasionEventUnitCount();
                DAT_TextManagerObject.renderNumberToScreenWithBlend(invasionUnitCount, DAT_ButtonW - 10 + DAT_ButtonX,
                    DAT_ButtonY + 6, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                break;
            }
            }
        }

    }
}
}
