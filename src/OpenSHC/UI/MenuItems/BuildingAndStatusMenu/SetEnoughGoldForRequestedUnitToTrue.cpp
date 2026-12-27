#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467010
        // FUNCTION: STRONGHOLDCRUSADER 0x00466E00
        void BuildingAndStatusMenu::SetEnoughGoldForRequestedUnitToTrue() { DAT_EnoughGoldForRequestedUnit = TRUE; }

    }
}
}
