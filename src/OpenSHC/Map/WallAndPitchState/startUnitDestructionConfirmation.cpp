#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode2;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501070
    // FUNCTION: STRONGHOLDCRUSADER 0x00500CF0
    void WallAndPitchState::startUnitDestructionConfirmation(int unitID)
    {
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
            && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT)) {
            this->id = unitID;
            this->state = 2;
            this->countdown = QDRF_WINDOW_TICKS;
            this->uid = DAT_UnitsState.units[unitID].uid;
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }
    }

}
}
