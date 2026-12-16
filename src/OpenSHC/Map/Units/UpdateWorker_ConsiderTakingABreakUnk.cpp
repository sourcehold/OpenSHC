#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0053CAC0
    BOOLEnum Units::UpdateWorker_ConsiderTakingABreakUnk(int unitID)
    {
        return OpenSHC::Map::Units::ConsiderHavingABreakNowUnk(
            unitID, (UnitState)(short)DAT_UnitsState.units[unitID].state.generic);
    }

}
}
