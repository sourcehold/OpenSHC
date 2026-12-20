#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459E40
    // FUNCTION: STRONGHOLDCRUSADER 0x00459C10
    void GameStateStructures::assignSelectionToKey(int number, int tribeID)
    {
        // measured: a for-loop over tribeIndex costs the match (100.0 -> 83.2). The original advances tribeIndex
        // right after the call, not at the bottom of the body, so the increment has to stay where it is.
        int tribeIndex = 0;
        int slotID = 0;
        while (tribeIndex < DAT_TribesState.tribes[tribeID].size) {
            int const unitID = DAT_TribesState.getUnitIDForIndexInTribe(tribeID, tribeIndex);
            tribeIndex++;
            if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL
                || DAT_UnitsState.units[unitID].dying != 0
                || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_LORD) {
                continue;
            }
            this->hotkeyTribes[number].units[slotID].id = unitID;
            this->hotkeyTribes[number].units[slotID].uid = DAT_UnitsState.units[unitID].uid;
            ++slotID;
            // If unit already bound to other key, delete it from key array and shift the array elements after that to
            // fill the hole.
            for (int hotkeyID = 0; hotkeyID < 10; ++hotkeyID) {
                if (hotkeyID == number) {
                    continue;
                }
                for (int slot = 0; slot < OPENSHC_MAX_UNITS; ++slot) {
                    if (this->hotkeyTribes[hotkeyID].units[slot].id == -1) {
                        break;
                    }
                    if (this->hotkeyTribes[hotkeyID].units[slot].id != unitID) {
                        continue;
                    }
                    for (; slot < OPENSHC_MAX_UNITS - 1; ++slot) {
                        this->hotkeyTribes[hotkeyID].units[slot].id = this->hotkeyTribes[hotkeyID].units[slot + 1].id;
                        this->hotkeyTribes[hotkeyID].units[slot].uid = this->hotkeyTribes[hotkeyID].units[slot + 1].uid;
                        if (this->hotkeyTribes[hotkeyID].units[slot].id == -1) {
                            break;
                        }
                    }
                    this->hotkeyTribes[hotkeyID].units[slot].id = -1;
                    this->hotkeyTribes[hotkeyID].units[slot].uid = -1;
                    break;
                }
            }
        }
    }

}
}
