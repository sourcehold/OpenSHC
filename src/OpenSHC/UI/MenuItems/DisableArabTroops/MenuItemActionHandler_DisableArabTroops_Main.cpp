#include "../DisableArabTroops.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace DisableArabTroops {

            using OpenSHC::UI::Enums::MenuModalType;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BB7C0
            // FUNCTION: STRONGHOLDCRUSADER 0x004BB650
            void MenuItemActionHandler_DisableArabTroops_Main(int troopIndex)
            {
                if ((uint)troopIndex <= 7) {
                    DAT_MapPropertiesState.SEC_MercRecruitable[troopIndex] ^= 1;
                    return;
                }
                if (troopIndex == -3) {
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_BUILDING_AVAILABILITY, FALSE);
                }
            }

        }
    }
}
}
