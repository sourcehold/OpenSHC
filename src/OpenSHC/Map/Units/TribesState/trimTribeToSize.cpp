#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/Enums/TribeState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522EF0
        void TribesState::trimTribeToSize(undefined4 tribeID, int smallerSize)
        {
            // fixme: the original ignores tribeID and trims the tribe in DAT_CurrentTribeID
            int const currentTribeID = DAT_CurrentTribeID::instance;
            int unitSelectionIndex = 0;
            TribesState* const shifted = (TribesState*)((char*)this + currentTribeID * sizeof(Tribe));
            if (this->tribes[currentTribeID].tribeState == Map::Units::Enums::TRS_FREE) {
                return;
            }
            int const size = shifted->tribes[0].size;
            if (size < smallerSize || size <= 0) {
                return;
            }
            for (; unitSelectionIndex < shifted->tribes[0].size;) {
                int const unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                    currentTribeID, unitSelectionIndex);
                UnitLogicStateShort const logicalState = DAT_UnitsState::instance.units[unitID].logicalState;
                ++unitSelectionIndex;
                if ((logicalState == (UnitLogicState)1 || logicalState == Map::Units::ULS_NORMAL
                        || logicalState == Map::Units::ULS_TRANSITIONING)
                    && unitSelectionIndex >= smallerSize) {
                    DAT_UnitsState::instance.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                }
            }
        }

    }
}
}
