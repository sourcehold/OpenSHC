// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../SaveLoadMap.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-macros.hpp"
#ifdef UNICODE
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#endif

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00494510
        // FUNCTION: STRONGHOLDCRUSADER 0x004943B0
        void SaveLoadMap::MenuItemActionHandler_SaveLoadMap_Buttons(int action)
        {
            switch (action) {
            case -1:
                // scroll up
                if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset > 0) {
                    --DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                }
                break;
            case -2:
                // scroll down
                if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset
                    < DAT_MenuTextInputState.fileListEntryCount - DAT_MenuTextInputState.fileListVisibleRowCount) {
                    ++DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                }
                break;
            case 2: {
                // The original copies the name and appends the extension inline, so the macros are used here.
                TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
                // load
                // An if around the body, so the early exit shares the case's resetMouseButtonStates call as in the
                // original.
                if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex != -1) {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                        && DAT_MenuTextInputState.DAT_ArrayOfMapIndices2
                                [DAT_MenuTextInputState
                                        .DAT_ArrayOfMapIndices[DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                                            + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset]
                                    - 1]
                            == 0) {
                        break;
                    }
                    int const listIndex = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                        + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                    _tcscpy(fileName,
                        DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[listIndex]));
                    // One resolve call per arm and != tests with the else arm last: the original lays the chain out
                    // this way.
                    if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_UNUSED_CREATE_SIEGE) {
                        // ".tmp"
                        _tcscat(fileName, TEXT(S__TMP_005A75A8));
                        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                    } else if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS) {
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                            // ".msv"
                            _tcscat(fileName, TEXT(S__MSV_005A7498));
                            OPENSHC_NAME_STORE_BARRIER();
                            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                        } else {
                            // ".sav"
                            _tcscat(fileName, TEXT(S__SAV_005A75A0));
                            OPENSHC_NAME_STORE_BARRIER();
                            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                        }
                    } else {
                        // ".map"
                        _tcscat(fileName, TEXT(S__MAP_005A2294));
                        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                    }
                    if (DAT_ResourceManager.doesFileOfActiveResourceExist()) {
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                            DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                            _tcscpy(DAT_GameSynchronyState.shortMapName,
                                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[listIndex]));
                            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_MULTIPLAYER_SAVE_TO_LOAD);
                        } else {
                            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 31;
                            DAT_MenuTextInputState.activateModalDialogAndClearText(
                                OpenSHC::UI::Enums::MMT_PROGRESS_BAR_BOX);
                            DAT_GameCore.mapLoadedForEditor = 1;
                        }
                    }
                }
                DAT_MouseState.resetMouseButtonStates();
                break;
            }
            case 3: {
                // The original copies the name and appends the extension inline, so the macros are used here.
                TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
                // save
                // An if around the body, so the early exit shares the case's resetMouseButtonStates call as in the
                // original.
                if (DAT_UserTextHandlerState.textContentLengthArray[DAT_UserTextHandlerState.textArrayIndex] != 0) {
                    // One resolve call per arm and != tests with the else arm last: the original lays the chain out
                    // this way.
                    if (DAT_MenuTextInputState.DAT_ArrayOfMapU3EndInt2 != 0) {
                        _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                        // ".tmp"
                        _tcscat(fileName, TEXT(S__TMP_005A75A8));
                        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                    } else if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES) {
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                            _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                            // ".msv"
                            _tcscat(fileName, TEXT(S__MSV_005A7498));
                            OPENSHC_NAME_STORE_BARRIER();
                            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                        } else {
                            _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                            // ".sav"
                            _tcscat(fileName, TEXT(S__SAV_005A75A0));
                            OPENSHC_NAME_STORE_BARRIER();
                            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, fileName);
                        }
                    } else {
                        _tcscpy(fileName, DAT_UserTextHandlerState.getCurrentText());
                        // ".map"
                        _tcscat(fileName, TEXT(S__MAP_005A2294));
                        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                    }
                    if (DAT_ResourceManager.doesFileOfActiveResourceExist()) {
                        DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 30;
                        DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_YES_NO_DIALOG);
                    } else if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        _tcscpy(DAT_GameSynchronyState.shortMapName, DAT_UserTextHandlerState.getCurrentText());
                        DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameCore.mapTimeInTicks;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_GameSynchronyState.computeUnitsHash();
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = 0;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SAVE);
                    } else {
                        DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 32;
                        DAT_MenuTextInputState.activateModalDialogAndClearText(
                            OpenSHC::UI::Enums::MMT_PROGRESS_BAR_BOX);
                    }
                    DAT_UserTextHandlerState.allowUserTextInput = 0;
                    DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
                    DAT_UserTextHandlerState.allowUserTextInput = 1;
                }
                DAT_MouseState.resetMouseButtonStates();
                break;
            }
            case 17:
                // back
                DAT_MenuTextInputState.popModalDialog();
                DAT_MenuTextInputState.dialogResult = -1;
                break;
            }
        }

    }
}
}
