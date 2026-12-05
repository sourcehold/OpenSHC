#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00522590
        void TribesState::addUnitToTribe(uint unitID, int tribeID)
        {
            this->tribes[tribeID].size = this->tribes[tribeID].size + 1;
            int const bitFlagsIndex = (int)unitID / 16;
            int const bitMaskIndex = (int)unitID % 16;
            this->tribes[tribeID].unitSelectionBitMasked[bitFlagsIndex]
                |= DAT_UnitSelectionDefinedData::instance.BitMaskHelper[bitMaskIndex];
            if (this->tribes[tribeID].selectionTargetUnitID == 0) {
                this->tribes[tribeID].selectionTargetUnitID = unitID;
            }
            DAT_UnitsState::instance.units[unitID].selectionTargetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            DAT_UnitsState::instance.units[unitID].tribeID = tribeID;
            DAT_UnitsState::instance.units[unitID].tribeUID = this->tribes[tribeID].uid;
            DAT_UnitsState::instance.units[unitID].idInTribe = this->tribes[tribeID].size;
            MACRO_CALL_MEMBER(TribesState_Func::setWhetherTribeContainsAnyUnits, this)(tribeID);
        }

    }
}
}
