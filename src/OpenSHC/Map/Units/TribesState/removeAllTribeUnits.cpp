#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525880
        // FUNCTION: STRONGHOLDCRUSADER 0x00525470
        void TribesState::removeAllTribeUnits(int tribeID)
        {
            int _index = 0;
            while (_index < this->tribes[tribeID].size) {
                int const _unitID = this->getUnitIDForIndexInTribe(tribeID, _index++);
                DAT_UnitsState.units[_unitID].logicalState = Map::Units::ULS_REMOVE;
            }
        }

    }
}
}
