#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051C360
        int TroopValueState::getValueOfTroopType(UnitType unitType)
        {
            switch (unitType) {
            case Map::Units::UT_E_MONK:
                return DAT_RenderingDefinedData.MONK;
            case Map::Units::UT_TUNNELER:
                return DAT_RenderingDefinedData.TUNNELER;
            case Map::Units::UT_A_ARCHER:
                return DAT_RenderingDefinedData.A_ARCHER;
            case Map::Units::UT_A_SLAVE:
                return DAT_RenderingDefinedData.SLAVE;
            case Map::Units::UT_A_SLINGER:
                return DAT_RenderingDefinedData.SLINGER;
            case Map::Units::UT_A_ASSASSIN:
                return DAT_RenderingDefinedData.ASSASSIN;
            case Map::Units::UT_A_HARCHER:
                return DAT_RenderingDefinedData.HARCHER;
            case Map::Units::UT_A_SWORDSMAN:
                return DAT_RenderingDefinedData.A_SWORDSMAN;
            case Map::Units::UT_A_FIRETHROWER:
                return DAT_RenderingDefinedData.FIRETHROWER;
            case Map::Units::UT_S_FBALLISTA:
                return DAT_RenderingDefinedData.S_FBALLISTA;
            case Map::Units::UT_S_CATAPULT:
                return DAT_RenderingDefinedData.CATAPULT;
            }
            if (unitType < Map::Units::UT_E_ARCHER) {
                return 0;
            }
            if (unitType <= Map::Units::UT_E_ENGINEER) {
                return DAT_RenderingDefinedData.NoRushTicks[unitType + Map::Units::UT_TUNNELER];
            }
            return 0;
        }

    }
}
}
