#include "../TextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Text::TextAlignment;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045E040
        // FUNCTION: STRONGHOLDCRUSADER 0x0045DE40
        void TextEditor::MenuItemRenderFunction_TextEditor_Buttons(int button)
        {
            switch (button) {
            case -1:
                DAT_PencilRenderCore.renderScrollArrowButton(0, 0);
                break;
            case -2:
                DAT_PencilRenderCore.renderScrollArrowButton(1, 0);
                return;
            case -4:
                if (DAT_TextEditorState.helpSectionHistoryStack[0] != -1) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (!DAT_ButtonCurrentlyInteracting) {
                        ( // "Back"
                            &DAT_TextManagerObject)
                            ->renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_HELP, 1, DAT_ButtonW / 2 + DAT_ButtonX,
                                DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18,
                                FALSE, 4);
                    } else {
                        ( // "Back"
                            &DAT_TextManagerObject)
                            ->renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_HELP, 1, DAT_ButtonW / 2 + DAT_ButtonX,
                                DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                                FALSE, 2);
                    }
                    return;
                }
                break;
            case -5:
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                if (!DAT_ButtonCurrentlyInteracting) {
                    ( // "Exit"
                        &DAT_TextManagerObject)
                        ->renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_HELP, 2, DAT_ButtonW / 2 + DAT_ButtonX,
                            DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18,
                            FALSE, 4);
                } else {
                    ( // "Exit"
                        &DAT_TextManagerObject)
                        ->renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_HELP, 2, DAT_ButtonW / 2 + DAT_ButtonX,
                            DAT_ButtonY + 7, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                            FALSE, 2);
                }
                return;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 20:
                // fixme: the original tests -4 here and in the inner switch (-4, -5), though this arm never sees them
                if (button == -4 && DAT_TextEditorState.helpSectionHistoryStack[0] == -1) {
                    break;
                }
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    DAT_PencilRenderCore.boxColor_0x0 = COL_BLACK.shortValue;
                } else {
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_000000;
                    DAT_PencilRenderCore.boxColor_0x0 = COL_WHITE.shortValue;
                }
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                switch (button) {
                case -4:
                    // "Back"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_HELP, 1, DAT_ButtonX,
                        DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW, DAT_TextManagerObject.textColor, 18, FALSE);
                    return;
                case -5:
                    // "Exit"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_HELP, 2, DAT_ButtonX,
                        DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW, DAT_TextManagerObject.textColor, 18, FALSE);
                    return;
                case 1:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Symbols"
                        (char*)S_SYMBOLS_005A5608, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 2:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "New Page"
                        (char*)S_NEW_PAGE_005A55FC, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 3:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Load"
                        (char*)S_LOAD_005A55F4, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 4:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Save"
                        (char*)S_SAVE_005A55EC, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 20:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "ScrSize"
                        (char*)S_SCRSIZE_005A55E4, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 5:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Pic"
                        (char*)S_PIC_005A55E0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 6:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Link"
                        (char*)S_LINK_005A55D8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 7:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "\\Link"
                        (char*)S__LINK_005A55D0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 8:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Font"
                        (char*)S_FONT_005A55C8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 9:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Centre"
                        (char*)S_CENTRE_005A55C0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 10:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "\\Centre"
                        (char*)S__CENTRE_005A55B8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 11:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Colour"
                        (char*)S_COLOUR_005A55B0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 12:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "LinkClr"
                        (char*)S_LINKCLR_005A55A8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 13:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Sound"
                        (char*)S_SOUND_005A55A0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 14:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "String"
                        (char*)S_STRING_005A5598, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 15:
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "Include"
                        (char*)S_INCLUDE_005A5590, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                }
                break;
            case 31:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "PIC"
                        S_PIC_005A558C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 2:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "FONT"
                        S_FONT_005A5584, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 3:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "COLOUR"
                        S_COLOUR_005A557C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 10:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "LINKCLR"
                        S_LINKCLR_005A5574, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 4:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "LINK"
                        S_LINK_005A556C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 5:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "\\LINK"
                        S__LINK_005A5564, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 7:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "CENTRE"
                        S_CENTRE_005A555C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 8:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "\\CENTRE"
                        S__CENTRE_005A5554, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 11:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "SOUND"
                        S_SOUND_005A554C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 12:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "STRING"
                        S_STRING_005A5544, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 14:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "INCLUDE"
                        S_INCLUDE_005A553C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                }
                break;
            case 32:
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_PencilRenderCore.boxColor_0x0 = COL_WHITE.shortValue;
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                } else {
                    DAT_PencilRenderCore.boxColor_0x0 = COL_BLACK.shortValue;
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                }
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        DAT_TextEditorState.graphicFileNames[DAT_TextEditorState
                                .helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                case 2:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextEditorState.getHelpFontName(
                            DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1]),
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 3:
                case 10:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_UserHelpDefinedData
                            .helpColors[DAT_TextEditorState
                                    .helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1]]
                            .name_0x0,
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 4:
                case 14:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        DAT_UserHelpDefinedData.HelpSections[DAT_TextEditorState
                                .helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                default:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    return;
                case 11:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        DAT_TextEditorState.soundFileNames[DAT_TextEditorState
                                .helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                case 12:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderNumberToScreen(
                        DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 1],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                }
                break;
            case 33:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    if (DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 2] == 0) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Left"
                        S_LEFT_005A5534, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                    return;
                case 2:
                case 3:
                case 10:
                case 12:
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                        DAT_PencilRenderCore.boxColor_0x0 = COL_WHITE.shortValue;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                        DAT_PencilRenderCore.boxColor_0x0 = COL_BLACK.shortValue;
                    }
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "PREV"
                        (char*)S_PREV_005A552C, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                }
                break;
            case 34:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    if (DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 2] == 1) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Centre"
                        S_CENTRE_005A55C0, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                    return;
                case 2:
                case 3:
                case 10:
                case 12:
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                        DAT_PencilRenderCore.boxColor_0x0 = COL_WHITE.shortValue;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                        DAT_PencilRenderCore.boxColor_0x0 = COL_BLACK.shortValue;
                    }
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.boxColor_0x0);
                    DAT_TextManagerObject.renderTextToScreenNoBlend(
                        // "NEXT"
                        (char*)S_NEXT_005A5524, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                }
                break;
            case 35:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    if (DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 2] == 2) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Right"
                        S_RIGHT_005A551C, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                }
                break;
            case 36:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.tokenAtCursor) {
                case 1:
                    if (DAT_TextEditorState.helpTextBuffer[DAT_TextEditorState.activeHelpHotspotIndex + 2] == 3) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Here"
                        S_HERE_005A5514, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                }
                break;
            }
        }

    }
}
}
