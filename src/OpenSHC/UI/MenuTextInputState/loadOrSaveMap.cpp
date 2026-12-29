#include "../MenuTextInputState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/SaveLoadMap.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Enums::MenuModalType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493C20
    // FUNCTION: STRONGHOLDCRUSADER 0x00493AC0
    void MenuTextInputState::loadOrSaveMap(MenuModalType dialogType)
    {
        DAT_MouseState.waitCursorToggle = 1;
        OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
        OpenSHC::OS::_memset(DAT_MinimapViewState.loadedMiniMap, 0, sizeof(DAT_MinimapViewState.loadedMiniMap));
        INT_00b95b64 = 1;
        DAT_ResourceManager.discoverMapFiles(
            // "maps\\*.tmp"
#ifdef OPENSHC_EXTREME
            TEXT(S_MAPSEXTREME_TMP_005A75E0));
#elif defined(UNICODE)
            TEXT(S_MAPS_TMP_005A75B0));
#else
            s_maps_tmp_005a75b0);
#endif
        DAT_ResourceManager.mapNames_filterMapsIfMapLock();
        this->fileListEntryCount = DAT_ResourceManager.mapFileCounter;
        int i = 0;
        // the match needs the counter outside the guard
        if (0 < DAT_ResourceManager.mapFileCounter) {
            for (; i < DAT_ResourceManager.mapFileCounter; ++i) {
                this->DAT_ArrayOfMapIndices[i] = i;
            }
        }
        if (this->fileListEntryCount != 0) {
            this->menuLoadGameRelativeSelectionIndex = 0;
        } else {
            this->menuLoadGameRelativeSelectionIndex = -1;
        }
        this->fileListSortOrder = 0;
        this->menuLoadGameRelativeSelectionOffset = 0;
        DAT_MouseState.waitCursorToggle = 0;
        this->lastListClickTime = 0;
        this->lastClickedListIndex = -1;
        this->DAT_ArrayOfMapU3EndInt2 = 1;
        this->fileListVisibleRowCount = 16;
        if (dialogType == OpenSHC::UI::Enums::MMT_LOAD_MAP) {
            this->activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_LOAD_MAP);
        } else {
            this->activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_SAVE_MAP);
            DAT_UserTextHandlerState.allowUserTextInput = 0;
            DAT_UserTextHandlerState.resetToTextIndex(2);
            DAT_UserTextHandlerState.moveCursorToEnd();
            DAT_UserTextHandlerState.allowUserTextInput = 1;
        }
        this->previewedListIndex = -1;
        OpenSHC::UI::MenuItems::SaveLoadMap::MenuItemActionHandler_SaveLoadMap_TableHeader(1);
    }

}
}
