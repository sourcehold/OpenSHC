#include "../LoadMap.func.hpp"

#include "OpenSHC/UI/MenuItems/SaveLoadMap.func.hpp"

#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00494A20
        // FUNCTION: STRONGHOLDCRUSADER 0x004948C0
        void LoadMap::MenuItemActionHandler_LoadMap_TableContent(int row)
        {
            DWORD const clickTime = timeGetTime();
            if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset + row
                < DAT_MenuTextInputState.fileListEntryCount) {
                DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex = row;
                if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset + row
                        == DAT_MenuTextInputState.lastClickedListIndex
                    && (int)(clickTime - DAT_MenuTextInputState.lastListClickTime) < 500) {
                    OpenSHC::UI::MenuItems::SaveLoadMap::MenuItemActionHandler_SaveLoadMap_Buttons(2);
                }
                DAT_MenuTextInputState.lastClickedListIndex = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                    + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
                DAT_MenuTextInputState.lastListClickTime = clickTime;
            }
        }

    }
}
}
