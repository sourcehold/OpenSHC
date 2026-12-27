#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Enums/TribeState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523270
        // FUNCTION: STRONGHOLDCRUSADER 0x00522EF0
        void TribesState::trimTribeToSize(int tribeID, int smallerSize)
        {
            // fixme: the original ignores tribeID and trims the tribe in DAT_CurrentTribeID
            int const currentTribeID = OpenSHC::DAT_CurrentTribeID;
            int unitSelectionIndex = 0;
            if (this->tribes[currentTribeID].tribeState == Map::Enums::TS_UNUSED) {
                return;
            }
            int const size = this->tribes[currentTribeID].size;
            if (size < smallerSize || size <= 0) {
                return;
            }
            while (unitSelectionIndex < this->tribes[currentTribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(currentTribeID, unitSelectionIndex);
                UnitLogicStateShort const logicalState = DAT_UnitsState.units[unitID].logicalState;
                ++unitSelectionIndex;
                if ((logicalState == Map::Units::ULS_SPAWNED || logicalState == Map::Units::ULS_NORMAL
                        || logicalState == Map::Units::ULS_TRANSITIONING)
                    && unitSelectionIndex >= smallerSize) {
                    DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                }
            }
        }

    }
}
}
