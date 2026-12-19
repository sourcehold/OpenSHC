#include "../TextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Text/Enums/HelpTextToken.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Text::Enums::HelpTextToken;

        // FUNCTION: STRONGHOLDCRUSADER 0x00461570
        void TextEditor::MenuItemActionHandler_TextEditor_TextInputRelatedUnk()
        {
            if (!DAT_TextEditorState.useAlternateHelpTab) {
                // the help text is only scrolled: by a line (244, 245), a page (250, 251) or to an end (246, 247)
                int const key = DAT_UserTextHandlerState.dequeueInputBufferChar();
                if (key < 240) {
                    return;
                }
                // 244, 247, 250 break to one store behind the switch; the rest store themselves (else the match drops)
                int offset;
                switch (key) {
                case 245:
                    offset = DAT_TextEditorState.helpContentScrollOffsetY;
                    if (offset
                        < max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0)
                            - 18) {
                        offset += 18;
                        if (offset > max(
                                DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0)) {
                            offset = max(
                                DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                        }
                    } else {
                        offset
                            = max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                    }
                    DAT_TextEditorState.helpContentScrollOffsetY = offset;
                    return;
                case 244:
                    offset = DAT_TextEditorState.helpContentScrollOffsetY;
                    if (offset >= 18) {
                        offset -= 18;
                    } else {
                        offset = 0;
                    }
                    break;
                case 246:
                    DAT_TextEditorState.helpContentScrollOffsetY = 0;
                    return;
                case 247:
                    offset = max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                    break;
                case 251:
                    offset = DAT_TextEditorState.helpContentScrollOffsetY;
                    if (offset
                        < max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0)
                            - DAT_TextEditorState.dialogContentHeight) {
                        offset += DAT_TextEditorState.dialogContentHeight;
                        if (offset > max(
                                DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0)) {
                            offset = max(
                                DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                        }
                    } else {
                        offset
                            = max(DAT_TextEditorState.topVisibleLineIndex - DAT_TextEditorState.dialogContentHeight, 0);
                    }
                    DAT_TextEditorState.helpContentScrollOffsetY = offset;
                    return;
                case 250:
                    offset = DAT_TextEditorState.helpContentScrollOffsetY;
                    if (offset >= DAT_TextEditorState.dialogContentHeight) {
                        offset -= DAT_TextEditorState.dialogContentHeight;
                    } else {
                        offset = 0;
                    }
                    break;
                default:
                    return;
                }
                DAT_TextEditorState.helpContentScrollOffsetY = offset;
                return;
            }
            int character = DAT_UserTextHandlerState.dequeueInputBufferChar();
            if (character != -1) {
                if (character < 240) {
                    // a typed character: a pending token is stepped over first
                    if (DAT_TextEditorState.pendingTokenTypeToSkip != OpenSHC::Text::Enums::HTT_NONE) {
                        DAT_TextEditorState.activeHelpHotspotIndex
                            += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                                (HelpTextToken)DAT_TextEditorState.pendingTokenTypeToSkip);
                        DAT_TextEditorState.pendingTokenTypeToSkip = OpenSHC::Text::Enums::HTT_NONE;
                    }
                // the gotos enter in front of the length test, which their arms always pass (the original's layout)
                insert:
                    if (!DAT_TextEditorState.isCustomTextMode || DAT_TextEditorState.customTextMaxLength < 0
                        || (int)wcslen(DAT_TextEditorState.DAT_PointerToTemporaryTextMemory)
                            < DAT_TextEditorState.customTextMaxLength) {
                        for (int i = DAT_TextEditorState.customHelpTextLength;
                            i >= DAT_TextEditorState.activeHelpHotspotIndex; --i) {
                            DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i + 1]
                                = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i];
                        }
                        DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]
                            = DAT_WideCharMultiByteState.singleMultiByteToWideChar((char)character);
                        ++DAT_TextEditorState.customHelpTextLength;
                        ++DAT_TextEditorState.activeHelpHotspotIndex;
                    }
                } else {
                    switch (character) {
                    case 240:
                        if (!DAT_TextEditorState.isCustomTextMode) {
                            character = OpenSHC::Text::Enums::HTT_TAB;
                            // to the one insert block: behind a flag the match is lower
                            goto insert;
                        }
                        break;
                    case 241:
                        if (!DAT_TextEditorState.isCustomTextMode) {
                            character = OpenSHC::Text::Enums::HTT_NEWPARAGRAPH;
                            // as in 240
                            goto insert;
                        }
                        break;
                    case 242: {
                        // left; the cursor is re-read from the state, as in 243, 248, 249 (a local loses the match)
                        if (DAT_TextEditorState.activeHelpHotspotIndex > 0) {
                            int const token
                                = DAT_TextEditorState
                                      .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex - 1];
                            if (token >= 32) {
                                --DAT_TextEditorState.activeHelpHotspotIndex;
                            } else {
                                DAT_TextEditorState.activeHelpHotspotIndex
                                    -= DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength((HelpTextToken)token);
                            }
                        }
                        break;
                    }
                    case 243: {
                        // right
                        if (DAT_TextEditorState.activeHelpHotspotIndex < DAT_TextEditorState.customHelpTextLength) {
                            int const token
                                = DAT_TextEditorState
                                      .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex];
                            if (token >= 32) {
                                ++DAT_TextEditorState.activeHelpHotspotIndex;
                            } else {
                                DAT_TextEditorState.activeHelpHotspotIndex
                                    += DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength((HelpTextToken)token);
                            }
                        }
                        break;
                    }
                    case 244:
                        DAT_TextEditorState.field_0x2396c = -1;
                        DAT_TextEditorState.setTextRenderingLogic();
                        break;
                    case 245:
                        DAT_TextEditorState.field_0x2396c = 1;
                        DAT_TextEditorState.setTextRenderingLogic();
                        break;
                    case 246:
                        DAT_TextEditorState.activeHelpHotspotIndex = 0;
                        break;
                    case 247:
                        DAT_TextEditorState.activeHelpHotspotIndex = DAT_TextEditorState.customHelpTextLength;
                        break;
                    case 248: {
                        // removes what stands in front of the cursor: the rest moves down, the terminator included
                        if (DAT_TextEditorState.activeHelpHotspotIndex > 0) {
                            int const advance = DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength(
                                (HelpTextToken)DAT_TextEditorState
                                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex - 1]);
                            for (int i = DAT_TextEditorState.activeHelpHotspotIndex;
                                i < DAT_TextEditorState.customHelpTextLength + advance; ++i) {
                                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i - advance]
                                    = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i];
                                if (DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i] == L'\0') {
                                    break;
                                }
                            }
                            DAT_TextEditorState.customHelpTextLength -= advance;
                            DAT_TextEditorState.activeHelpHotspotIndex -= advance;
                        }
                        break;
                    }
                    case 249: {
                        // removes what stands at the cursor
                        int const advance
                            = DAT_TextEditorState.helpToken_getHelpTokenAdvanceLength((HelpTextToken)DAT_TextEditorState
                                    .DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex]);
                        if (DAT_TextEditorState.activeHelpHotspotIndex < DAT_TextEditorState.customHelpTextLength) {
                            for (int i = DAT_TextEditorState.activeHelpHotspotIndex;
                                i < DAT_TextEditorState.customHelpTextLength + advance; ++i) {
                                DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i]
                                    = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i + advance];
                                if (DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[i] == L'\0') {
                                    break;
                                }
                            }
                            DAT_TextEditorState.customHelpTextLength -= advance;
                        }
                        break;
                    }
                    }
                }
                DAT_TextEditorState.initializeAndLayoutHelpText();
            }
            if (DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex] < 32) {
                DAT_TextEditorState.field_0x23970
                    = DAT_TextEditorState.DAT_PointerToTemporaryTextMemory[DAT_TextEditorState.activeHelpHotspotIndex];
                return;
            }
            DAT_TextEditorState.field_0x23970 = 0;
        }

    }
}
}
