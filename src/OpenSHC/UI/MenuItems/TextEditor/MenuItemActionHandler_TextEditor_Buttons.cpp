// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../TextEditor.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/Enums/HelpTextToken.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Text::Enums::HelpTextToken;

        // FUNCTION: STRONGHOLDCRUSADER 0x00462340
        void TextEditor::MenuItemActionHandler_TextEditor_Buttons(int buttonID, ...)
        {
            switch (buttonID) {
            case -1: {
                int scrollY = DAT_TextEditorState.helpContentScrollOffsetY;
                if (scrollY >= 18) {
                    scrollY -= 18;
                } else {
                    scrollY = 0;
                }
                DAT_TextEditorState.helpContentScrollOffsetY = scrollY;
                break;
            }
            case -2: {
                int scrollY = DAT_TextEditorState.helpContentScrollOffsetY;
                if (scrollY
                    < max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0) - 18) {
                    scrollY += 18;
                    if (scrollY
                        > max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0)) {
                        scrollY
                            = max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                    }
                } else {
                    scrollY = max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                }
                DAT_TextEditorState.helpContentScrollOffsetY = scrollY;
                break;
            }
            case -3:
                if (DAT_TextEditorState.useAlternateHelpTab) {
                    if (DAT_TextEditorState.field_0x23964 >= 0) {
                        DAT_TextEditorState.activeHelpHotspotIndex = DAT_TextEditorState.field_0x23964;
                    }
                } else if (DAT_TextEditorState.currentLinkId >= 0) {
                    DAT_TextEditorState.openUnusedHelpTextEditorDialog(DAT_TextEditorState.currentLinkId);
                }
                break;
            case -4:
                if (DAT_TextEditorState.helpSectionHistoryStack[0] != -1) {
                    DAT_TextEditorState.popHelpDialogStack();
                }
                break;
            case -5:
                DAT_TextEditorState.openUnusedHelpTextEditorDialog(-1);
                break;
            case 1:
                DAT_TextEditorState.helpDialogSubMode = DAT_TextEditorState.helpDialogSubMode == 0;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 2:
                DAT_TextEditorState.customHelpTextLength = 0;
                DAT_TextEditorState.graphicFileCount = 0;
                DAT_TextEditorState.helpContentScrollOffsetY = 0;
                DAT_TextEditorState.topVisibleLineIndex = -1;
                *DAT_TextEditorState.DAT_PointerToTemporaryTextMemory = L'\0';
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 3:
                DAT_ResourceManager.strFileTitle[0] = '\0';
                DAT_ResourceManager.strFile[0] = '\0';
                // "Select help file to load"
                if (DAT_ResourceManager.showOpenHelpFileDialog(s_Select_help_file_to_load_005a5894)) {
                    if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                        DAT_TextEditorState.openUnusedHelpTextEditorDialog(
                            DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle));
                    }
                }
                break;
            case 4:
                if (DAT_TextEditorState.customHelpTextLength != 0) {
                    strcpy(DAT_ResourceManager.strFileTitle,
                        DAT_UserHelpDefinedData.HelpSections[DAT_TextEditorState.currentHelpSectionID]);
                    strcpy(DAT_ResourceManager.strFile,
                        DAT_UserHelpDefinedData.HelpSections[DAT_TextEditorState.currentHelpSectionID]);
                    if (DAT_ResourceManager.showSaveHelpFileDialog()) {
                        if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                            DAT_TextEditorState.currentHelpSectionID
                                = DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle);
                            DAT_TextEditorState.saveHelpFileToResource();
                        }
                    }
                }
                break;
            case 5:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager.strFileTitle[0] = '\0';
                DAT_ResourceManager.strFile[0] = '\0';
                if (DAT_ResourceManager.showOpenGfxFileDialog()) {
                    if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                        int const graphicID
                            = DAT_TextEditorState.findOrAddHelpGraphicName(DAT_ResourceManager.strFileTitle);
                        DAT_TextEditorState.loadHelpSectionGraphics();
                        DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_PIC);
                        DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_PIC;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                            = (WCHAR)graphicID;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2] = 0;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 3]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_PIC;
                        DAT_TextEditorState.activeHelpHotspotIndex
                            += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_PIC);
                        DAT_TextEditorState.initializeAndLayoutHelpText();
                    }
                }
                break;
            case 6:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager.strFileTitle[0] = '\0';
                DAT_ResourceManager.strFile[0] = '\0';
                // "Select help file to link to"
                if (DAT_ResourceManager.showOpenHelpFileDialog(s_Select_help_file_to_link_to_005a5878)) {
                    if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                        int const sectionID
                            = DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle);
                        DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_LINK);
                        DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_LINK;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                            = (WCHAR)sectionID;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_LINK;
                        DAT_TextEditorState.activeHelpHotspotIndex
                            += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_LINK);
                        DAT_TextEditorState.initializeAndLayoutHelpText();
                    }
                }
                break;
            case 7:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_ENDLINK);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_ENDLINK;
                DAT_TextEditorState.activeHelpHotspotIndex
                    += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_ENDLINK);
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 8:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_FONT);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_FONT;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                    = 17;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_FONT;
                DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_FONT;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 9:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_CENTRE);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_CENTRE;
                DAT_TextEditorState.activeHelpHotspotIndex
                    += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_CENTRE);
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 10:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_ENDCENTRE);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_ENDCENTRE;
                DAT_TextEditorState.activeHelpHotspotIndex
                    += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_ENDCENTRE);
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 11:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_COLOUR);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_COLOUR;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                    = 1;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_COLOUR;
                DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_COLOUR;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 12:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_LINKCOLOUR);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                    = 11;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 13:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager.strFileTitle[0] = '\0';
                DAT_ResourceManager.strFile[0] = '\0';
                if (DAT_ResourceManager.showOpenSoundFileDialog()) {
                    if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                        int const soundID = DAT_TextEditorState.findOrAddSoundName(DAT_ResourceManager.strFileTitle);
                        DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_SOUND);
                        DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_SOUND;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                            = (WCHAR)soundID;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_SOUND;
                        DAT_TextEditorState.activeHelpHotspotIndex
                            += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(OpenSHC::Text::Enums::HTT_SOUND);
                        DAT_TextEditorState.initializeAndLayoutHelpText();
                    }
                }
                break;
            case 14:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_STRING);
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_STRING;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                    = 0;
                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_STRING;
                DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_STRING;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 15:
                if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState.activeHelpHotspotIndex
                        += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                            (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                    DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager.strFileTitle[0] = '\0';
                DAT_ResourceManager.strFile[0] = '\0';
                // "Select help file to include"
                if (DAT_ResourceManager.showOpenHelpFileDialog(s_Select_help_file_to_include_005a585c)) {
                    if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                        int const sectionID
                            = DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle);
                        DAT_TextEditorState.helpToken_insertSpaceForHelpTextToken(OpenSHC::Text::Enums::HTT_INCLUDE);
                        DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_INCLUDE;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                            = (WCHAR)sectionID;
                        DAT_TextEditorState
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_INCLUDE;
                        DAT_TextEditorState.activeHelpHotspotIndex
                            += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                                OpenSHC::Text::Enums::HTT_INCLUDE);
                        DAT_TextEditorState.initializeAndLayoutHelpText();
                    }
                }
                break;
            case 20:
                DAT_TextEditorState.useWideHelpLayout ^= 1;
                if (DAT_TextEditorState.useWideHelpLayout == 0) {
                    DAT_TextEditorState.setHelpWindowBounds(DAT_TextEditorState.dialogX + 10,
                        DAT_TextEditorState.dialogY + 10, DAT_TextEditorState.dialogWidth - 40,
                        DAT_TextEditorState.dialogHeight - 45);
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                }
                DAT_TextEditorState.dialogContentX = DAT_TextEditorState.dialogX + 10;
                DAT_TextEditorState.dialogContentY = DAT_TextEditorState.dialogY + 10;
                DAT_TextEditorState.dialogContentWidth = 664;
                DAT_TextEditorState.dialogContentHeight = 291;
                DAT_TextEditorState.initializeAndLayoutHelpText();
                break;
            case 32:
                switch (DAT_TextEditorState.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_LINK:
                    DAT_ResourceManager.strFileTitle[0] = '\0';
                    DAT_ResourceManager.strFile[0] = '\0';
                    // "Select help file to link to"
                    if (DAT_ResourceManager.showOpenHelpFileDialog(s_Select_help_file_to_link_to_005a5878)) {
                        if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                            DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                                = (WCHAR)DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle);
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_INCLUDE:
                    DAT_ResourceManager.strFileTitle[0] = '\0';
                    DAT_ResourceManager.strFile[0] = '\0';
                    // "Select help file to include"
                    if (DAT_ResourceManager.showOpenHelpFileDialog(s_Select_help_file_to_include_005a585c)) {
                        if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                            DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                                = (WCHAR)DAT_TextEditorState.findOrAddHelpSectionName(DAT_ResourceManager.strFileTitle);
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_ResourceManager.strFileTitle[0] = '\0';
                    DAT_ResourceManager.strFile[0] = '\0';
                    if (DAT_ResourceManager.showOpenGfxFileDialog()) {
                        if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                            DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                                = (WCHAR)DAT_TextEditorState.findOrAddHelpGraphicName(DAT_ResourceManager.strFileTitle);
                            DAT_TextEditorState.loadHelpSectionGraphics();
                            DAT_TextEditorState.initializeAndLayoutHelpText();
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_SOUND:
                    DAT_ResourceManager.strFileTitle[0] = '\0';
                    DAT_ResourceManager.strFile[0] = '\0';
                    if (DAT_ResourceManager.showOpenSoundFileDialog()) {
                        if (strlen(DAT_ResourceManager.strFileTitle) != 0) {
                            DAT_TextEditorState
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 1]
                                = (WCHAR)DAT_TextEditorState.findOrAddSoundName(DAT_ResourceManager.strFileTitle);
                            DAT_TextEditorState.initializeAndLayoutHelpText();
                        }
                    }
                    break;
                }
                break;
            case 33:
                switch (DAT_TextEditorState.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        = 0;
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                case OpenSHC::Text::Enums::HTT_FONT: {
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    text[hotspot + 1] = (WCHAR)DAT_TextEditorState.getPrevHelpSectionID(text[hotspot + 1]);
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                }
                case OpenSHC::Text::Enums::HTT_COLOUR:
                case OpenSHC::Text::Enums::HTT_LINKCOLOUR: {
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    text[hotspot + 1] = (WCHAR)DAT_TextEditorState.getPrevHelpColorEntryIndex(text[hotspot + 1]);
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                }
                case OpenSHC::Text::Enums::HTT_STRING: {
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    // one string slot back, of 20
                    text[hotspot + 1] = (WCHAR)((text[hotspot + 1] + 19) % 20);
                    break;
                }
                }
                break;
            case 34:
                switch (DAT_TextEditorState.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        = 1;
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                case OpenSHC::Text::Enums::HTT_FONT: {
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    text[hotspot + 1] = (WCHAR)DAT_TextEditorState.getNextHelpSectionID(text[hotspot + 1]);
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                }
                case OpenSHC::Text::Enums::HTT_COLOUR:
                case OpenSHC::Text::Enums::HTT_LINKCOLOUR: {
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    text[hotspot + 1] = (WCHAR)DAT_TextEditorState.getNextHelpColorEntryIndex(text[hotspot + 1]);
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                    break;
                }
                case OpenSHC::Text::Enums::HTT_STRING: {
                    WCHAR* const text = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState.activeHelpHotspotIndex;
                    // one string slot on, of 20
                    text[hotspot + 1] = (WCHAR)((text[hotspot + 1] + 1) % 20);
                    break;
                }
                }
                break;
            case 35:
                if (DAT_TextEditorState.field_0x23970 == OpenSHC::Text::Enums::HTT_PIC) {
                    DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        = 2;
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                }
                break;
            case 36:
                if (DAT_TextEditorState.field_0x23970 == OpenSHC::Text::Enums::HTT_PIC) {
                    DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex + 2]
                        = 3;
                    DAT_TextEditorState.initializeAndLayoutHelpText();
                }
                break;
            default:
                break;
            }
        }

    }
}
}
