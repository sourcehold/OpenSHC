#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005236C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523340
        void TribesState::storeDeerXAndYinMapInfo(undefined4 x, undefined4 y)
        {
            for (int i = 0; i < 4; ++i) {
                if (DAT_GameState.mapAndTime.deerSpawnLocationsXY[i].x == 0) {
                    DAT_GameState.mapAndTime.deerSpawnLocationsXY[i].x = x;
                    DAT_GameState.mapAndTime.deerSpawnLocationsXY[i].y = y;
                }
            }
        }

    }
}
}
