#include "../Game.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLosses.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x0044aa70
void Game::ProcessUnitValueLoss(int value)
{
    if (value > 0) {
        DAT_CurrentPlayerUnitLosses::instance += value;
    }
}

}
