#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode2;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501150
    // FUNCTION: STRONGHOLDCRUSADER 0x00500DD0
    void WallAndPitchState::placePitchDitch(int pitchID)
    {
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
            && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT)) {
            if (this->countdown == 0) {
                this->countdown = QDRF_WINDOW_TICKS;
                this->index = 0;
                this->counter = 0;
            }
            if (this->index < 100) {
                this->wallPlacementInfoArray[this->index].tile_OR_pitchID = pitchID;
                this->index += 1;
                this->counter += 1;
                this->countdown = QDRF_WINDOW_TICKS;
            }
        }
    }

}
}
