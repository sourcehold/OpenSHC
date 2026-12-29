#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/SaveLoadMap.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"

namespace OpenSHC {
namespace UI {

    using Game::GameMode;
    using Synchrony::GameCommandType;
    using UI::Enums::MenuModalType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00496A10
    // FUNCTION: STRONGHOLDCRUSADER 0x004968A0
    void MenuTextInputState::loadOrSaveGame(int action)
    {
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
            && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
            && DAT_GameSynchronyState.isSaveInProgress == 1 && action == 10) {
            this->clearAnyOtherModalDialogs();
            return;
        }
        DAT_MouseState.waitCursorToggle = 1;
        OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
        OS::_memset(DAT_MinimapViewState.loadedMiniMap, 0, 80000);
        INT_00b95b64 = 1;
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
            && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
            TSTRING savesPath(DAT_ResourceManager.paths_getSavesPath(true));
            savesPath.append(TEXT("*.msv"), 5);
            DAT_ResourceManager.discoverMapFiles(savesPath.c_str());
            this->fileListEntryCount = DAT_ResourceManager.mapFileCounter;
            for (int i = 0; i < DAT_ResourceManager.mapFileCounter; i++) {
                this->DAT_ArrayOfMapIndices[i] = i;
                // indexed by map number, which counts from 1
                this->DAT_ArrayOfMapIndices2[i - 1] = 1;
                if (action != 10) {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = i;
                    DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)(Synchrony::GCT_LOAD_MAP_HEADER
                        | Synchrony::GCT_MULTIPLAYER_INITIATE_ANNOUNCE_HOST));
                }
            }
        } else {
            TSTRING savesPath(DAT_ResourceManager.paths_getSavesPath(true));
            savesPath.append(TEXT("*.sav"), 5);
            DAT_ResourceManager.discoverMapFiles(savesPath.c_str());
            this->fileListEntryCount = DAT_ResourceManager.mapFileCounter;
            for (int i = 0; i < DAT_ResourceManager.mapFileCounter; i++) {
                this->DAT_ArrayOfMapIndices[i] = i;
            }
        }
        DAT_MouseState.waitCursorToggle = 0;
        this->fileListSortOrder = 0;
        this->menuLoadGameRelativeSelectionOffset = 0;
        if (!this->fileListEntryCount) {
            this->menuLoadGameRelativeSelectionIndex = -1;
        } else {
            this->menuLoadGameRelativeSelectionIndex = 0;
        }
        // the list state reset written out in each arm (hoisted above the branch again after allocation): the
        // second store of 16 gives the constant enough benefit to keep a register of its own, ebp, as in the original
        if (action == 9) {
            this->lastListClickTime = 0;
            this->lastClickedListIndex = -1;
            this->DAT_ArrayOfMapU3EndInt2 = 0;
            this->previewedListIndex = -1;
            this->fileListVisibleRowCount = 16;
            this->activateModalDialogAndClearText(UI::Enums::MMT_LOAD_MAP);
            this->fileListContext = 1;
            // restore where the list was left, unless that is past its end now
            if (this->menuLoadGameRelativeSelectionIndex != -1) {
                this->menuLoadGameRelativeSelectionIndex = this->savedListSelection1;
                this->menuLoadGameRelativeSelectionOffset = this->savedListOffset1;
                this->fileListSortOrder = this->savedListSortOrder1;
                if (this->menuLoadGameRelativeSelectionOffset + this->menuLoadGameRelativeSelectionIndex
                    >= this->fileListEntryCount) {
                    this->menuLoadGameRelativeSelectionIndex = 0;
                    this->menuLoadGameRelativeSelectionOffset = 0;
                }
            }
        } else {
            this->lastListClickTime = 0;
            this->lastClickedListIndex = -1;
            this->DAT_ArrayOfMapU3EndInt2 = 0;
            this->previewedListIndex = -1;
            this->fileListVisibleRowCount = 16;
            this->activateModalDialogAndClearText(UI::Enums::MMT_SAVE_MAP);
            DAT_UserTextHandlerState.allowUserTextInput = 0;
            DAT_UserTextHandlerState.resetToTextIndex(2);
            DAT_UserTextHandlerState.moveCursorToEnd();
            DAT_UserTextHandlerState.allowUserTextInput = 1;
            this->fileListContext = 3;
            // restore where the list was left, unless that is past its end now
            if (this->menuLoadGameRelativeSelectionIndex != -1) {
                this->menuLoadGameRelativeSelectionIndex = this->savedListSelection2;
                this->menuLoadGameRelativeSelectionOffset = this->savedListOffset2;
                this->fileListSortOrder = this->savedListSortOrder2;
                if (this->menuLoadGameRelativeSelectionOffset + this->menuLoadGameRelativeSelectionIndex
                    >= this->fileListEntryCount) {
                    this->menuLoadGameRelativeSelectionOffset = 0;
                    this->menuLoadGameRelativeSelectionIndex = 0;
                }
            }
        }
        UI::MenuItems::SaveLoadMap::MenuItemActionHandler_SaveLoadMap_TableHeader(-1 - this->fileListSortOrder);
    }
}
}
