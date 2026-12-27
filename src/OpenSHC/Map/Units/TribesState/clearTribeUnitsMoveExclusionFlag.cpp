#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524410
        // FUNCTION: STRONGHOLDCRUSADER 0x00524000
        void TribesState::clearTribeUnitsMoveExclusionFlag(int tribeID)
        {
            int _unitSelectionIndex = 0;
            while (_unitSelectionIndex < this->tribes[tribeID].size) {
                int const _unitID = this->getUnitIDForIndexInTribe(tribeID, _unitSelectionIndex);
                _unitSelectionIndex++;
                if (DAT_UnitsState.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[_unitID].dying) {
                    DAT_UnitsState.units[_unitID].rallyRelatedFlag = 0;
                }
            }
        }

    }
}
}
