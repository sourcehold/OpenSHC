#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F970
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F550
        BOOLEnum UnitsState::ifAnyUnitOnSameTileIsLadder(int tile)
        {
            for (int unitID = DAT_TileMapState.UnitLayer[tile]; unitID != 0;
                unitID = this->units[unitID].nextUnitOnTheSameTile) {
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_LADDER
                    && this->units[unitID].state.ladderman == OpenSHC::Map::Units::States::USLD_HOLDING_LADDER) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
