#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00466E00
        void BuildingAndStatusMenu::SetEnoughGoldForRequestedUnitToTrueUnk()
        {
            DAT_EnoughGoldForRequestedUnit::instance = TRUE;
        }

    }
}
}
