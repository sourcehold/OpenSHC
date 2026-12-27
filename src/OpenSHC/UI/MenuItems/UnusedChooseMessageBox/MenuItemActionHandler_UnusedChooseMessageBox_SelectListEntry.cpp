#include "../UnusedChooseMessageBox.func.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BF890
        // FUNCTION: STRONGHOLDCRUSADER 0x004BF720
        void UnusedChooseMessageBox::MenuItemActionHandler_UnusedChooseMessageBox_SelectListEntry(int row)
        {
            DWORD const currentTime = timeGetTime();
            int const absoluteIndex = DAT_MapPropertiesState.offset + row;
            if (absoluteIndex < (int)DAT_MapPropertiesState.total) {
                DAT_MapPropertiesState.indexStored = row;
                DAT_MapPropertiesState.value = DAT_MapPropertiesState.unknownArray_01[absoluteIndex];
                DAT_MapPropertiesState.selectedAbsoluteIndex = absoluteIndex;
                DAT_MapPropertiesState.selectionTime = currentTime;
            }
        }

    }
}
}
