#include "../TribesState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005244E0
        // FUNCTION: STRONGHOLDCRUSADER 0x005240D0
        int TribesState::getFirstUnitInTribeThatIsOnXTerrain(int selectionID)
        {
            int const _size = this->tribes[selectionID].size;
            int _unitSelectionIndex = 0;
            while (_unitSelectionIndex < _size) {
                int const _unitID = this->getUnitIDForIndexInTribe(selectionID, _unitSelectionIndex);
                _unitSelectionIndex++;
                if (DAT_UnitsState.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[_unitID].dying
                    && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[_unitID].tile] & LogicHelpers::L_MOAT)) {
                    return _unitID;
                }
            }
            return 0;
        }

    }
}
}
