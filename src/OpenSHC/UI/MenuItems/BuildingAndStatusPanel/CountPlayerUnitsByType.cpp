#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitTypeRelatedCounter.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Map::Units::Unit;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004405A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00440360
        void BuildingAndStatusPanel::CountPlayerUnitsByType()
        {
            int const player = DAT_GameSynchronyState.currentPlayerSlotID;
            OS::_memset(DAT_UnitTypeRelatedCounter, 0, sizeof(DAT_UnitTypeRelatedCounter));
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                Unit const& unit = DAT_UnitsState.units[unitID];
                if (unit.logicalState != Map::Units::ULS_INVISIBLE && unit.owner == player && !unit.isStalked) {
                    int const unitType = unit.unitType;
                    // Caged dogs and burning animals are not counted.
                    if (unitType >= Map::Units::UT_PEASANT
                        && (unitType <= Map::Units::UT_FIREEATER || unitType >= Map::Units::UT_A_ARCHER)) {
                        ++DAT_UnitTypeRelatedCounter[unitType];
                    }
                }
            }
        }

    }
}
}
