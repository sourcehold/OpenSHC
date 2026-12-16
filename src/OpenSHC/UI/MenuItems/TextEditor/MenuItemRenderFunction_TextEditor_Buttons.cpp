#include "../TextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADER 0x0045DE40
        void TextEditor::MenuItemRenderFunction_TextEditor_Buttons(int button, ...)
        {
            switch (button) {
            case -1:
                DAT_PencilRenderCore.renderUpDownButtonUnk(0, 0);
                break;
            case -2:
                DAT_PencilRenderCore.renderUpDownButtonUnk(1, 0);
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
                    DAT_PencilRenderCore.otherColorUnk_0x0 = COL_BLACK.shortValue;
                } else {
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_000000;
                    DAT_PencilRenderCore.otherColorUnk_0x0 = COL_WHITE.shortValue;
                }
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                switch (button) {
                case -4:
                    // "Back"
                    DAT_TextManagerObject.renderText2(OpenSHC::DE::SHCDE::TEXT_HELP, 1, DAT_ButtonX, DAT_ButtonY + 3,
                        (TextAlignment)DAT_ButtonW, DAT_TextManagerObject.textColor, 18, FALSE);
                    return;
                case -5:
                    // "Exit"
                    DAT_TextManagerObject.renderText2(OpenSHC::DE::SHCDE::TEXT_HELP, 2, DAT_ButtonX, DAT_ButtonY + 3,
                        (TextAlignment)DAT_ButtonW, DAT_TextManagerObject.textColor, 18, FALSE);
                    return;
                case 1:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Symbols"
                        (char*)s_Symbols_005a5608, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 2:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "New Page"
                        (char*)s_New_Page_005a55fc, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 3:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Load"
                        (char*)s_Load_005a55f4, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 4:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Save"
                        (char*)s_Save_005a55ec, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 20:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "ScrSize"
                        (char*)s_ScrSize_005a55e4, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 5:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Pic"
                        (char*)s_Pic_005a55e0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 6:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Link"
                        (char*)s_Link_005a55d8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 7:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "\\Link"
                        (char*)s__Link_005a55d0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 8:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Font"
                        (char*)s_Font_005a55c8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 9:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Centre"
                        (char*)s_Centre_005a55c0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 10:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "\\Centre"
                        (char*)s__Centre_005a55b8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 11:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Colour"
                        (char*)s_Colour_005a55b0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 12:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "LinkClr"
                        (char*)s_LinkClr_005a55a8, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 13:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Sound"
                        (char*)s_Sound_005a55a0, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 14:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "String"
                        (char*)s_String_005a5598, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                case 15:
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "Include"
                        (char*)s_Include_005a5590, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                    return;
                }
                break;
            case 31:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "PIC"
                        s_PIC_005a558c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 2:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "FONT"
                        s_FONT_005a5584, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 3:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "COLOUR"
                        s_COLOUR_005a557c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 10:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "LINKCLR"
                        s_LINKCLR_005a5574, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 4:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "LINK"
                        s_LINK_005a556c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 5:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "\\LINK"
                        s__LINK_005a5564, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 7:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "CENTRE"
                        s_CENTRE_005a555c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 8:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "\\CENTRE"
                        s__CENTRE_005a5554, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 11:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "SOUND"
                        s_SOUND_005a554c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 12:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "STRING"
                        s_STRING_005a5544, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 14:
                    DAT_TextManagerObject.renderTextToScreen(
                        // "INCLUDE"
                        s_INCLUDE_005a553c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                }
                break;
            case 32:
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_PencilRenderCore.otherColorUnk_0x0 = COL_WHITE.shortValue;
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                } else {
                    DAT_PencilRenderCore.otherColorUnk_0x0 = COL_BLACK.shortValue;
                    DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                }
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderTextToScreen2(
                        DAT_TextEditorState.graphicFileNames[DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                case 2:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextEditorState.getHelpSectionText(DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]),
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 3:
                case 10:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_UserHelpDefinedData
                            .field_0x7a16c[DAT_TextEditorState
                                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]]
                            .name_0x0,
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
                    return;
                case 4:
                case 14:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderTextToScreen2(
                        DAT_UserHelpDefinedData.HelpSections[DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                default:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                    return;
                case 11:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderTextToScreen2(
                        DAT_TextEditorState.soundFileNames[DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                    return;
                case 12:
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderNumberToScreen(
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1],
                        DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, DAT_TextManagerObject.textColor, 19,
                        FALSE);
                }
                break;
            case 33:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    if (DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        == 0) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Left"
                        s_Left_005a5534, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                    return;
                case 2:
                case 3:
                case 10:
                case 12:
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                        DAT_PencilRenderCore.otherColorUnk_0x0 = COL_WHITE.shortValue;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                        DAT_PencilRenderCore.otherColorUnk_0x0 = COL_BLACK.shortValue;
                    }
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "PREV"
                        (char*)s_PREV_005a552c, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                }
                break;
            case 34:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    if (DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        == 1) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Centre"
                        s_Centre_005a55c0, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                    return;
                case 2:
                case 3:
                case 10:
                case 12:
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                        DAT_PencilRenderCore.otherColorUnk_0x0 = COL_WHITE.shortValue;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                        DAT_PencilRenderCore.otherColorUnk_0x0 = COL_BLACK.shortValue;
                    }
                    DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, DAT_PencilRenderCore.otherColorUnk_0x0);
                    DAT_TextManagerObject.renderTextToScreen2(
                        // "NEXT"
                        (char*)s_NEXT_005a5524, DAT_ButtonX, DAT_ButtonY + 3, (TextAlignment)DAT_ButtonW,
                        DAT_TextManagerObject.textColor, 19, FALSE);
                }
                break;
            case 35:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    if (DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        == 2) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Right"
                        s_Right_005a551c, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                }
                break;
            case 36:
                DAT_PencilRenderCore.drawColorBox(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, COL_BLACK.shortValue);
                switch (DAT_TextEditorState.field_0x23970) {
                case 1:
                    if (DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        == 3) {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_0000FF;
                    } else {
                        DAT_TextManagerObject.textColor = OpenSHC::Rendering::Colors::COL_FFFFFF;
                    }
                    DAT_TextManagerObject.renderTextToScreen(
                        // "Here"
                        s_Here_005a5514, DAT_ButtonX + 3, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT,
                        DAT_TextManagerObject.textColor, 19, FALSE, 0);
                }
                break;
            }
        }

    }
}
}
