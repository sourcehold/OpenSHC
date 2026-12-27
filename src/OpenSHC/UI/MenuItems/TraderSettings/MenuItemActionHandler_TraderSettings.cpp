#include "../TraderSettings.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace TraderSettings {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BA940
            // FUNCTION: STRONGHOLDCRUSADER 0x004BA780
            void MenuItemActionHandler_TraderSettings(int button)
            {
                // Buttons -1, -2, ... switch the trader's goods on or off in the order field_0x345c lists them.
                if (button < 0) {
                    // The row in a local: -1 - button written into the index loses the match
                    int const row = -1 - button;
                    DAT_MapPropertiesState.SEC_Section1065
                        .tradeabilityArray[DAT_MissionAestheticsDefinedData.editorResourceRowTypes[row]] ^= TRUE;
                    return;
                }
                switch (button) {
                case 37:
                    // OK: close the dialog.
                    DAT_MenuModalComposition1.activateModalDialog(Enums::MMT_NONE, FALSE);
                    break;
                case 1111:
                    // The goods selected in the list.
                    DAT_MapPropertiesState.SEC_Section1065.tradeabilityArray[DAT_MissionAestheticsDefinedData
                            .editorResourceRowTypes[DAT_MapPropertiesState.indexStored]] ^= TRUE;
                    break;
                }
            }

        }
    }
}
}
