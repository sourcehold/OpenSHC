#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADER 0x0043A860
            void MenuItemActionHandler_BuildingAndStatusMenu_BuildingHelpTextButton()
            {
                if (DAT_BuildingsState.field_0x18e04c != 0) {
                    DAT_TextEditorState.openBuildingHelpDialog(DAT_BuildingsState.field_0x18e050);
                }
            }

        }
    }
}
}
