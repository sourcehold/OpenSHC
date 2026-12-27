#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C6E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051C360
        int TroopValueState::getValueOfTroopType(UnitType unitType)
        {
            switch (unitType) {
            case Map::Units::UT_E_MONK:
                return DAT_RenderingDefinedData2.MONK;
            case Map::Units::UT_TUNNELER:
                return DAT_RenderingDefinedData2.TUNNELER;
            case Map::Units::UT_A_ARCHER:
                return DAT_RenderingDefinedData2.A_ARCHER;
            case Map::Units::UT_A_SLAVE:
                return DAT_RenderingDefinedData2.SLAVE;
            case Map::Units::UT_A_SLINGER:
                return DAT_RenderingDefinedData2.SLINGER;
            case Map::Units::UT_A_ASSASSIN:
                return DAT_RenderingDefinedData2.ASSASSIN;
            case Map::Units::UT_A_HARCHER:
                return DAT_RenderingDefinedData2.HARCHER;
            case Map::Units::UT_A_SWORDSMAN:
                return DAT_RenderingDefinedData2.A_SWORDSMAN;
            case Map::Units::UT_A_FIRETHROWER:
                return DAT_RenderingDefinedData2.FIRETHROWER;
            case Map::Units::UT_S_FBALLISTA:
                return DAT_RenderingDefinedData2.S_FBALLISTA;
            case Map::Units::UT_S_CATAPULT:
                return DAT_RenderingDefinedData2.CATAPULT;
            }
            if (unitType < Map::Units::UT_E_ARCHER) {
                return 0;
            }
            if (unitType <= Map::Units::UT_E_ENGINEER) {
                return DAT_RenderingDefinedData2.NoRushTicks[unitType + Map::Units::UT_TUNNELER];
            }
            return 0;
        }

    }
}
}
