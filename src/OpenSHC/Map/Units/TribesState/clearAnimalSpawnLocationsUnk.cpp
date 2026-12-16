#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Location/Point4ShortXY.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005232E0
        void TribesState::clearAnimalSpawnLocationsUnk()
        {
            for (int _slot = 0; _slot < 4; ++_slot) {
                DAT_GameState.mapAndTime.deerSpawnLocationsXY[_slot].x = 0;
                DAT_GameState.mapAndTime.deerSpawnLocationsXY[_slot].y = 0;
                DAT_GameState.mapAndTime.lionLocationsXY[_slot].x = 0;
                DAT_GameState.mapAndTime.lionLocationsXY[_slot].y = 0;
                DAT_GameState.mapAndTime.rabbitSpawnXY[_slot][0] = 0;
                DAT_GameState.mapAndTime.rabbitSpawnXY[_slot][1] = 0;
                DAT_GameState.mapAndTime.camelSpawnXY[_slot].x = 0;
                DAT_GameState.mapAndTime.camelSpawnXY[_slot].y = 0;
            }
            DAT_GameState.mapAndTime.animalSpawnSlotCursor = 0;
        }

    }
}
}
