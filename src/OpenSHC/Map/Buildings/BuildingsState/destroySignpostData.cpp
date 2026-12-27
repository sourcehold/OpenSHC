#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F250
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F240
        void BuildingsState::destroySignpostData(int buildingID)
        {
            for (int slot = 0; slot < 8; ++slot) {
                if (DAT_GameState.mapAndTime.signpostIDs[slot] == buildingID) {
                    DAT_GameState.mapAndTime.signpostIDs[slot] = 0;
                    DAT_GameState.mapAndTime.signpostEntryData[slot].x = 0;
                    DAT_GameState.mapAndTime.signpostEntryData[slot].y = 0;
                    DAT_GameState.mapAndTime.signpostEntryData[slot].tile = 0;
                    DAT_GameState.mapAndTime.signpostEntryData[slot].unknown = 0;
                }
            }
        }

    }
}
}
