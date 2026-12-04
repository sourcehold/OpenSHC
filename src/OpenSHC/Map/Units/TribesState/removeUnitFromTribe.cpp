#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/Enums/TribeState.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00525A70
        void TribesState::removeUnitFromTribe(uint unitID, int tribeID)
        {
            if (DAT_UnitsState::instance.units[unitID].tribeID != 0
                || ((int)this->tribes[tribeID].unitSelectionBitMasked[(int)unitID / 16]
                       & (int)DAT_UnitSelectionDefinedData::instance.BitMaskHelper[(int)unitID % 16])
                    != 0) {
                short const size = this->tribes[tribeID].size;
                if (size > 0) {
                    this->tribes[tribeID].size = size - 1;
                }
                if (this->tribes[tribeID].size <= 0) {
                    this->tribes[tribeID].tribeState = Map::Units::Enums::TRS_EMPTY;
                }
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
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::setTargetUnitForTribe, this)(tribeID);
                }
            }
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::setWhetherTribeContainsAnyUnits, this)(tribeID);
        }

    }
}
}
