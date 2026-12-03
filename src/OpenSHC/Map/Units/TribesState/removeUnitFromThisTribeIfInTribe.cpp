#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522630
        void TribesState::removeUnitFromThisTribeIfInTribe(uint unitID, int tribeID)
        {
            /*
              The import had this guard with an empty body; the original returns. Like
              removeUnitFromTribe, unitID is divided and taken modulo as a signed int, and
              the selection-bit test is a 32-bit `test` of a movsx'd field against a
              movzx'd mask.
             */
            if (DAT_UnitsState::instance.units[unitID].tribeID == 0
                && ((int)this->tribes[tribeID].unitSelectionBitMasked[(int)unitID / 16]
                       & (int)DAT_UnitSelectionDefinedData::instance.BitMaskHelper[(int)unitID % 16])
                    == 0) {
                return;
            }
            short const _size = this->tribes[tribeID].size;
            if (0 < _size) {
                this->tribes[tribeID].size = _size - 1;
            }
            if (this->tribes[tribeID].size <= 0) {
                this->tribes[tribeID].tribeState = 3;
            }
            /*
              The word index and the bit index get a local each before the compound
              assignment: the original divides before it multiplies the tribe ID, which
              frees ebp to keep the tribe's base for the reads after it.
             */
            int const wordIndex = (int)unitID / 16;
            int const bitIndex = (int)unitID % 16;
            this->tribes[tribeID].unitSelectionBitMasked[wordIndex]
                &= DAT_UnitSelectionDefinedData::instance.BitMaskHelper2[bitIndex];
            if (DAT_UnitsState::instance.units[unitID].tribeID == tribeID) {
                DAT_UnitsState::instance.units[unitID].selectionTargetUnitID = 0;
                DAT_UnitsState::instance.units[unitID].tribeID = 0;
                DAT_UnitsState::instance.units[unitID].idInTribe = 0;
            }
            if ((int)this->tribes[tribeID].selectionTargetUnitID == unitID) {
                this->tribes[tribeID].selectionTargetUnitID = -1;
            }
        }

    }
}
}
