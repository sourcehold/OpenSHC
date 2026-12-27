#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005304A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00530080
        BOOLEnum UnitsState::isComputerManagedNonPeasant(int unitID)
        {
            // the unit type is loaded zero-extended but used as a signed short afterwards
            short const unitType = this->units[unitID].unitType;
            if (unitType == OpenSHC::Map::Units::UT_PEASANT) {
                return FALSE;
            }
            return DAT_UnitPropertiesDefinedData.COMPUTER_MANAGED[unitType] != 0;
        }

    }
}
}
