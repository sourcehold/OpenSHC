#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524550
        // FUNCTION: STRONGHOLDCRUSADER 0x00524140
        BOOLEnum TribesState::tribeHasActiveLaddermanUnit(int tribeID)
        {
            int const _size = this->tribes[tribeID].size;
            int unitSelectionIndex = 0;
            while (unitSelectionIndex < _size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying
                    && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_LADDER
                    && DAT_UnitsState.units[unitID].state.ladderman == Map::Units::States::USLD_HOLDING_LADDER) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
