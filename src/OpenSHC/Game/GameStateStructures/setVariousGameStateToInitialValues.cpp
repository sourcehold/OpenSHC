#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458BC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00458990
    void GameStateStructures::setVariousGameStateToInitialValues()
    {
        this->mapAndTime.totalGameTicks = 0;
        this->mapAndTime.treeSpreadCounter = 0;
        this->mapAndTime.treeSpreadInterval = TRSP_INITIAL_INTERVAL;
        this->mapAndTime.gameOver = FALSE;
        this->mapAndTime.singlePlayerHasKeepAndGranary = FALSE;
        this->mapAndTime.eventCountdownRabbitInfestation = 0;
        this->mapAndTime.gameEventRelatedCountdown = 0;
        this->mapAndTime.signpostNoBuildDistance = SPR_DEFAULT_NO_BUILD_DISTANCE;
        this->mapAndTime.isInvasionImminent = 0;
    }

}
}
