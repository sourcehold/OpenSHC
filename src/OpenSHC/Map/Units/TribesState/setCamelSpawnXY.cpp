#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523760
        // FUNCTION: STRONGHOLDCRUSADER 0x005233E0
        void TribesState::setCamelSpawnXY(undefined4 x, undefined4 y)
        {
            for (int i = 0; i < countof(DAT_GameState.mapAndTime.camelSpawnXY); ++i) {
                if (DAT_GameState.mapAndTime.camelSpawnXY[i].x == 0) {
                    DAT_GameState.mapAndTime.camelSpawnXY[i].x = x;
                    DAT_GameState.mapAndTime.camelSpawnXY[i].y = y;
                }
            }
        }

    }
}
}
