#include "../Game.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B030
// FUNCTION: STRONGHOLDCRUSADER 0x0045AE00
void Game::VersionUpgradeResetTeams() { DAT_GameState.resetTeams(); }

}
