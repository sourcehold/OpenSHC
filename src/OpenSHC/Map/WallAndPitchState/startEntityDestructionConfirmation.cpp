#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode2;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501030
    // FUNCTION: STRONGHOLDCRUSADER 0x00500CB0
    void WallAndPitchState::startEntityDestructionConfirmation(int entityID)
    {
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
            && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT)) {
            this->id = entityID;
            this->state = 1;
            this->countdown = QDRF_WINDOW_TICKS;
            this->uid = DAT_EntityState.entityArray[entityID].uid;
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }
    }

}
}
