#include "../Game.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x0045AE00
void Game::VersionUpgradeResetTeams()
{
    MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::resetTeams, DAT_GameState::ptr)();
}

}
