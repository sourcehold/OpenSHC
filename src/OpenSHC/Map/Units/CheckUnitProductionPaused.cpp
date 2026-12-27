#include "../Units.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00531170
    // FUNCTION: STRONGHOLDCRUSADER 0x00530D50
    BOOLEnum Units::CheckUnitProductionPaused(int unitID) { return DAT_UnitsState.units[unitID].isResting == 1; }

}
}
