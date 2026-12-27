#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522910
        // FUNCTION: STRONGHOLDCRUSADER 0x00522590
        void TribesState::addUnitToTribe(int unitID, int tribeID)
        {
            this->tribes[tribeID].size++;
            int const bitFlagsIndex = unitID / 16;
            int const bitMaskIndex = unitID % 16;
            this->tribes[tribeID].unitSelectionBitMasked[bitFlagsIndex]
                |= DAT_UnitSelectionDefinedData.BitMaskHelper[bitMaskIndex];
            if (this->tribes[tribeID].selectionTargetUnitID == 0) {
                this->tribes[tribeID].selectionTargetUnitID = unitID;
            }
            DAT_UnitsState.units[unitID].selectionTargetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            DAT_UnitsState.units[unitID].tribeID = tribeID;
            DAT_UnitsState.units[unitID].tribeUID = this->tribes[tribeID].uid;
            DAT_UnitsState.units[unitID].idInTribe = this->tribes[tribeID].size;
            this->setWhetherTribeContainsAnyUnits(tribeID);
        }

    }
}
}
