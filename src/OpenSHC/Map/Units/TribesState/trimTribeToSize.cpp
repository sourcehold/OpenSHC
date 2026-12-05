#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitLogicState;

        // FUNCTION: STRONGHOLDCRUSADER 0x00522EF0
        void TribesState::trimTribeToSize(undefined4 tribeID, int smallerSize)
        {
            int const currentTribeID = DAT_CurrentTribeID::instance;
            int unitSelectionIndex = 0;
            /*
              The tribe is reached through a TribesState pointer shifted by the tribe, not a
              `Tribe&`: the original takes `lea ebp, [eax + edi]` and reads the size as
              `[ebp + 0x5c]`, where a reference folds the `tribes` offset into the base
              (0.93 against 1.0 in quick_diff). The tribe is DAT_CurrentTribeID, read once;
              the tribeID parameter is unused, as in the original.
             */
            TribesState* const _tb = (TribesState*)((char*)this + currentTribeID * sizeof(Tribe));
            if (this->tribes[currentTribeID].tribeState == 0) {
                return;
            }
            int const size = _tb->tribes[0].size;
            if (size < smallerSize || size <= 0) {
                return;
            }
            do {
                int const unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                    currentTribeID, unitSelectionIndex);
                UnitLogicStateShort const value = DAT_UnitsState::instance.units[unitID].logicalState;
                unitSelectionIndex = unitSelectionIndex + 1;
                if ((value == (UnitLogicState)1 || value == Map::Units::ULS_NORMAL
                        || value == Map::Units::ULS_TRANSITIONING)
                    && unitSelectionIndex >= smallerSize) {
                    DAT_UnitsState::instance.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                }
            } while (unitSelectionIndex < _tb->tribes[0].size);
        }

    }
}
}
