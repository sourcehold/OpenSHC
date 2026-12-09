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
                int scrollY = DAT_TextEditorState::instance.helpContentScrollOffsetY;
                if (scrollY >= 18) {
                    scrollY -= 18;
                } else {
                    scrollY = 0;
                }
                DAT_TextEditorState::instance.helpContentScrollOffsetY = scrollY;
                return;
            }
            case -2: {
                int scrollY = DAT_TextEditorState::instance.helpContentScrollOffsetY;
                if (scrollY < max(DAT_TextEditorState::instance.topVisibleLineIndex
                                      - DAT_TextEditorState::instance.dialogContentHeight,
                                  0)
                        - 18) {
                    scrollY += 18;
                    if (scrollY > max(DAT_TextEditorState::instance.topVisibleLineIndex
                                - DAT_TextEditorState::instance.dialogContentHeight,
                            0)) {
                        scrollY = max(DAT_TextEditorState::instance.topVisibleLineIndex
                                - DAT_TextEditorState::instance.dialogContentHeight,
                            0);
                    }
                } else {
                    scrollY = max(DAT_TextEditorState::instance.topVisibleLineIndex
                            - DAT_TextEditorState::instance.dialogContentHeight,
                        0);
                }
                DAT_TextEditorState::instance.helpContentScrollOffsetY = scrollY;
                return;
            }
            case -3:
                if (DAT_TextEditorState::instance.useAlternateHelpTab != 0) {
                    if (0 <= DAT_TextEditorState::instance.field_0x23964) {
                        DAT_TextEditorState::instance.activeHelpHotspotIndex
                            = DAT_TextEditorState::instance.field_0x23964;
                    }
                } else if (0 <= DAT_TextEditorState::instance.currentLinkId) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::openUnusedHelpTextEditorDialog,
                        DAT_TextEditorState::ptr)(DAT_TextEditorState::instance.currentLinkId);
                }
                break;
            case -4:
                if (DAT_TextEditorState::instance.helpSectionHistoryStack[0] != -1) {
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::popHelpDialogStack, DAT_TextEditorState::ptr)();
                }
                break;
            case -5:
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::openUnusedHelpTextEditorDialog, DAT_TextEditorState::ptr)(-1);
                return;
            case 1:
                DAT_TextEditorState::instance.helpDialogSubMode = DAT_TextEditorState::instance.helpDialogSubMode == 0;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 2:
                DAT_TextEditorState::instance.customHelpTextLength = 0;
                DAT_TextEditorState::instance.graphicFileCount = 0;
                DAT_TextEditorState::instance.helpContentScrollOffsetY = 0;
                DAT_TextEditorState::instance.topVisibleLineIndex = -1;
                *DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory = L'\0';
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 3:
                DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                DAT_ResourceManager::instance.strFile[0] = '\0';
                if (MACRO_CALL_MEMBER(OpenSHC::IO::ResourceManager_Func::showOpenHelpFileDialog,
                        // "Select help file to load"
                        DAT_ResourceManager::ptr)(s_Select_help_file_to_load_005a5894)) {
                    if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::openUnusedHelpTextEditorDialog,
                            DAT_TextEditorState::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle));
                    }
                }
                break;
            case 4:
                if (DAT_TextEditorState::instance.customHelpTextLength != 0) {
                    strcpy(DAT_ResourceManager::instance.strFileTitle,
                        DAT_UserHelpDefinedData::instance
                            .HelpSections[DAT_TextEditorState::instance.currentHelpSectionID]);
                    strcpy(DAT_ResourceManager::instance.strFile,
                        DAT_UserHelpDefinedData::instance
                            .HelpSections[DAT_TextEditorState::instance.currentHelpSectionID]);
                    if (MACRO_CALL_MEMBER(
                            OpenSHC::IO::ResourceManager_Func::showSaveHelpFileDialog, DAT_ResourceManager::ptr)()) {
                        if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                            DAT_TextEditorState::instance.currentHelpSectionID
                                = MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                    DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::saveHelpFileToResource,
                                DAT_TextEditorState::ptr)();
                        }
                    }
                }
                break;
            case 5:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                DAT_ResourceManager::instance.strFile[0] = '\0';
                if (MACRO_CALL_MEMBER(
                        OpenSHC::IO::ResourceManager_Func::showOpenGfxFileDialog, DAT_ResourceManager::ptr)()) {
                    if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                        int const graphicID
                            = MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddHelpGraphicName,
                                DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextEditorState_Func::loadHelpSectionGraphics, DAT_TextEditorState::ptr)();
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_PIC);
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_PIC;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1]
                            = (WCHAR)graphicID;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                            = 0;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 3]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_PIC;
                        DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_PIC);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                            DAT_TextEditorState::ptr)();
                        return;
                    }
                }
                break;
            case 6:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                DAT_ResourceManager::instance.strFile[0] = '\0';
                if (MACRO_CALL_MEMBER(OpenSHC::IO::ResourceManager_Func::showOpenHelpFileDialog,
                        // "Select help file to link to"
                        DAT_ResourceManager::ptr)(s_Select_help_file_to_link_to_005a5878)) {
                    if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                        int const sectionID
                            = MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_LINK);
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_LINK;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1]
                            = (WCHAR)sectionID;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_LINK;
                        DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_LINK);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                            DAT_TextEditorState::ptr)();
                        return;
                    }
                }
                break;
            case 7:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_ENDLINK);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_ENDLINK;
                DAT_TextEditorState::instance.activeHelpHotspotIndex
                    += MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_ENDLINK);
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 8:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_FONT);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_FONT;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1] = 17;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_FONT;
                DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_FONT;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 9:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_CENTRE);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_CENTRE;
                DAT_TextEditorState::instance.activeHelpHotspotIndex
                    += MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_CENTRE);
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 10:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_ENDCENTRE);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_ENDCENTRE;
                DAT_TextEditorState::instance.activeHelpHotspotIndex
                    += MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_ENDCENTRE);
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 11:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_COLOUR);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_COLOUR;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1] = 1;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_COLOUR;
                DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_COLOUR;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 12:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_LINKCOLOUR);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1] = 11;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_LINKCOLOUR;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 13:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                DAT_ResourceManager::instance.strFile[0] = '\0';
                if (MACRO_CALL_MEMBER(
                        OpenSHC::IO::ResourceManager_Func::showOpenSoundFileDialog, DAT_ResourceManager::ptr)()) {
                    if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                        int const soundID = MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddSoundName,
                            DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_SOUND);
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_SOUND;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1]
                            = (WCHAR)soundID;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_SOUND;
                        DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_SOUND);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                            DAT_TextEditorState::ptr)();
                        return;
                    }
                }
                break;
            case 14:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                    DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_STRING);
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_STRING;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1] = 0;
                DAT_TextEditorState::instance
                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                    = (WCHAR)OpenSHC::Text::Enums::HTT_STRING;
                DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_STRING;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 15:
                if (DAT_TextEditorState::instance.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                    DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                        DAT_TextEditorState::ptr)((HelpTextToken)DAT_TextEditorState::instance.pendingTokenTypeToSkip);
                    DAT_TextEditorState::instance.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                }
                DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                DAT_ResourceManager::instance.strFile[0] = '\0';
                if (MACRO_CALL_MEMBER(OpenSHC::IO::ResourceManager_Func::showOpenHelpFileDialog,
                        // "Select help file to include"
                        DAT_ResourceManager::ptr)(s_Select_help_file_to_include_005a585c)) {
                    if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                        int const sectionID
                            = MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::helpToken_insertSpaceForHelpTextToken,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_INCLUDE);
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_INCLUDE;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 1]
                            = (WCHAR)sectionID;
                        DAT_TextEditorState::instance
                            .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2]
                            = (WCHAR)OpenSHC::Text::Enums::HTT_INCLUDE;
                        DAT_TextEditorState::instance.activeHelpHotspotIndex += MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextEditorState_Func::helpToken_getHelpTokenAdvanceLength,
                            DAT_TextEditorState::ptr)(OpenSHC::Text::Enums::HTT_INCLUDE);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                            DAT_TextEditorState::ptr)();
                        return;
                    }
                }
                break;
            case 20:
                DAT_TextEditorState::instance.useWideHelpLayout ^= 1;
                if (DAT_TextEditorState::instance.useWideHelpLayout == 0) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::setHelpWindowBounds,
                        DAT_TextEditorState::ptr)(DAT_TextEditorState::instance.dialogX + 10,
                        DAT_TextEditorState::instance.dialogY + 10, DAT_TextEditorState::instance.dialogWidth - 40,
                        DAT_TextEditorState::instance.dialogHeight - 45);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                }
                DAT_TextEditorState::instance.dialogContentX = DAT_TextEditorState::instance.dialogX + 10;
                DAT_TextEditorState::instance.dialogContentY = DAT_TextEditorState::instance.dialogY + 10;
                DAT_TextEditorState::instance.dialogContentWidth = 664;
                DAT_TextEditorState::instance.dialogContentHeight = 291;
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                return;
            case 32:
                switch (DAT_TextEditorState::instance.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_LINK:
                    DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                    DAT_ResourceManager::instance.strFile[0] = '\0';
                    if (MACRO_CALL_MEMBER(OpenSHC::IO::ResourceManager_Func::showOpenHelpFileDialog,
                            // "Select help file to link to"
                            DAT_ResourceManager::ptr)(s_Select_help_file_to_link_to_005a5878)) {
                        if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                            DAT_TextEditorState::instance
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex
                                    + 1]
                                = (WCHAR)MACRO_CALL_MEMBER(
                                    OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                    DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_INCLUDE:
                    DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                    DAT_ResourceManager::instance.strFile[0] = '\0';
                    if (MACRO_CALL_MEMBER(OpenSHC::IO::ResourceManager_Func::showOpenHelpFileDialog,
                            // "Select help file to include"
                            DAT_ResourceManager::ptr)(s_Select_help_file_to_include_005a585c)) {
                        if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                            DAT_TextEditorState::instance
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex
                                    + 1]
                                = (WCHAR)MACRO_CALL_MEMBER(
                                    OpenSHC::Text::TextEditorState_Func::findOrAddHelpSectionName,
                                    DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                    DAT_ResourceManager::instance.strFile[0] = '\0';
                    if (MACRO_CALL_MEMBER(
                            OpenSHC::IO::ResourceManager_Func::showOpenGfxFileDialog, DAT_ResourceManager::ptr)()) {
                        if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                            DAT_TextEditorState::instance
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex
                                    + 1]
                                = (WCHAR)MACRO_CALL_MEMBER(
                                    OpenSHC::Text::TextEditorState_Func::findOrAddHelpGraphicName,
                                    DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::loadHelpSectionGraphics,
                                DAT_TextEditorState::ptr)();
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                                DAT_TextEditorState::ptr)();
                        }
                    }
                    break;
                case OpenSHC::Text::Enums::HTT_SOUND:
                    DAT_ResourceManager::instance.strFileTitle[0] = '\0';
                    DAT_ResourceManager::instance.strFile[0] = '\0';
                    if (MACRO_CALL_MEMBER(
                            OpenSHC::IO::ResourceManager_Func::showOpenSoundFileDialog, DAT_ResourceManager::ptr)()) {
                        if (strlen(DAT_ResourceManager::instance.strFileTitle) != 0) {
                            DAT_TextEditorState::instance
                                .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex
                                    + 1]
                                = (WCHAR)MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::findOrAddSoundName,
                                    DAT_TextEditorState::ptr)(DAT_ResourceManager::instance.strFileTitle);
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText,
                                DAT_TextEditorState::ptr)();
                        }
                    }
                    break;
                }
                break;
            case 33:
                switch (DAT_TextEditorState::instance.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_TextEditorState::instance
                        .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2] = 0;
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                case OpenSHC::Text::Enums::HTT_FONT: {
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    text[hotspot + 1]
                        = (WCHAR)MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::getPrevHelpSectionID,
                            DAT_TextEditorState::ptr)(text[hotspot + 1]);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                }
                case OpenSHC::Text::Enums::HTT_COLOUR:
                case OpenSHC::Text::Enums::HTT_LINKCOLOUR: {
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    text[hotspot + 1]
                        = (WCHAR)MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::getPrevHelpColorEntryIndex,
                            DAT_TextEditorState::ptr)(text[hotspot + 1]);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                }
                case OpenSHC::Text::Enums::HTT_STRING: {
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    // one string slot back, of 20
                    text[hotspot + 1] = (WCHAR)((text[hotspot + 1] + 19) % 20);
                }
                }
                break;
            case 0:
            case 16:
            case 17:
            case 18:
            case 19:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
                break;
            case 34:
                switch (DAT_TextEditorState::instance.field_0x23970) {
                case OpenSHC::Text::Enums::HTT_PIC:
                    DAT_TextEditorState::instance
                        .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2] = 1;
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                case OpenSHC::Text::Enums::HTT_FONT: {
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    text[hotspot + 1]
                        = (WCHAR)MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::getNextHelpSectionID,
                            DAT_TextEditorState::ptr)(text[hotspot + 1]);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                }
                case OpenSHC::Text::Enums::HTT_COLOUR:
                case OpenSHC::Text::Enums::HTT_LINKCOLOUR: {
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    text[hotspot + 1]
                        = (WCHAR)MACRO_CALL_MEMBER(OpenSHC::Text::TextEditorState_Func::getNextHelpColorEntryIndex,
                            DAT_TextEditorState::ptr)(text[hotspot + 1]);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                    return;
                }
                case OpenSHC::Text::Enums::HTT_STRING: {
                    WCHAR* const text = DAT_TextEditorState::instance.DAT_PointerToTemporaryTextMemory;
                    int const hotspot = DAT_TextEditorState::instance.activeHelpHotspotIndex;
                    // one string slot on, of 20
                    text[hotspot + 1] = (WCHAR)((text[hotspot + 1] + 1) % 20);
                }
                }
                break;
            case 35:
                if (DAT_TextEditorState::instance.field_0x23970 == OpenSHC::Text::Enums::HTT_PIC) {
                    DAT_TextEditorState::instance
                        .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2] = 2;
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                }
                break;
            case 36:
                if (DAT_TextEditorState::instance.field_0x23970 == OpenSHC::Text::Enums::HTT_PIC) {
                    DAT_TextEditorState::instance
                        .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState::instance.activeHelpHotspotIndex + 2] = 3;
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextEditorState_Func::initializeAndLayoutHelpText, DAT_TextEditorState::ptr)();
                }
                break;
            default:
                break;
            }
        }

    }
}
}
