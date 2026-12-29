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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493AE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00493980
    void MenuTextInputState::activateLoadOrSaveMapUI(MenuModalType loadOrSaveMap)
    {
        DAT_MouseState.waitCursorToggle = 1;
        OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
        OpenSHC::OS::_memset(DAT_MinimapViewState.loadedMiniMap, 0, sizeof(DAT_MinimapViewState.loadedMiniMap));
        INT_00b95b64 = 1;
        DAT_ResourceManager.discoverMapFiles(
#ifdef OPENSHC_EXTREME
            // Crusader Extreme lists the maps of its own folder
            TEXT(S_MAPSEXTREME_MAP_005A649C));
#elif defined(UNICODE)
            // "maps\\*.map"
            TEXT(S_MAPS_MAP_005A64B0));
#else
            // "maps\\*.map"
            s_maps_map_005a64b0);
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
        this->fileListSortOrder = 0;
        this->menuLoadGameRelativeSelectionOffset = 0;
        if (this->fileListEntryCount == 0) {
            this->menuLoadGameRelativeSelectionIndex = -1;
        } else {
            this->menuLoadGameRelativeSelectionIndex = 0;
        }
        this->lastListClickTime = 0;
        this->lastClickedListIndex = -1;
        this->DAT_ArrayOfMapU3EndInt2 = 0;
        DAT_MouseState.waitCursorToggle = 0;
        this->fileListVisibleRowCount = 16;
        if (loadOrSaveMap == OpenSHC::UI::Enums::MMT_LOAD_MAP) {
            this->activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_LOAD_MAP);
        } else {
            this->activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_SAVE_MAP);
            DAT_UserTextHandlerState.allowUserTextInput = 0;
            DAT_UserTextHandlerState.resetToTextIndex(2);
            DAT_UserTextHandlerState.moveCursorToEnd();
            DAT_UserTextHandlerState.allowUserTextInput = 1;
        }
        this->previewedListIndex = -1;
        this->fileListContext = 2;
        if (this->menuLoadGameRelativeSelectionIndex != -1) {
            this->menuLoadGameRelativeSelectionIndex = this->savedListSelection3;
            this->menuLoadGameRelativeSelectionOffset = this->savedListOffset3;
            this->fileListSortOrder = this->savedListSortOrder3;
            if (this->menuLoadGameRelativeSelectionOffset + this->menuLoadGameRelativeSelectionIndex
                >= this->fileListEntryCount) {
                this->menuLoadGameRelativeSelectionIndex = 0;
                this->menuLoadGameRelativeSelectionOffset = 0;
            }
            OpenSHC::UI::MenuItems::SaveLoadMap::MenuItemActionHandler_SaveLoadMap_TableHeader(
                -1 - this->savedListSortOrder3);
        }
    }

}
}
