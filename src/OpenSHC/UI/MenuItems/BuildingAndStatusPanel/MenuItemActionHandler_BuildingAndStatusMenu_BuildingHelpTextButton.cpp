#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043AAA0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043A860
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_BuildingHelpTextButton()
        {
            if (DAT_BuildingsState.menuBuildingHelpName != 0) {
                DAT_TextEditorState.openBuildingHelpDialog(DAT_BuildingsState.menuBuildingHelpSectionID);
            }
        }

    }
}
}
