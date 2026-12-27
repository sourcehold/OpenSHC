#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode2;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005010B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00500D30
    void WallAndPitchState::resetWallPlacementInfo()
    {
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
            && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT)) {
            this->state = 3;
            this->countdown = QDRF_WINDOW_TICKS;
            this->index = 0;
            this->counter = 0;
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }
    }

}
}
