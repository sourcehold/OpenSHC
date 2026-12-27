#include "../BuildMenu.func.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004395D0
            // FUNCTION: STRONGHOLDCRUSADER 0x00439390
            void MenuItemRenderFunction_BuildMenu_CurrentlySelectedTroopsDeselectHelper(int slotID)
            {
                if (DAT_UnitsState.nHasOwnedUnitInSelection == 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                DAT_ButtonUnknownZero = FALSE;
                // the deselect buttons are slot IDs 20 to 27
                if (DAT_UnitsState.selectionSlots[slotID - 20] == -1) {
                    DAT_ButtonUnknownZero = TRUE;
                }
            }

        }
    }
}
}
