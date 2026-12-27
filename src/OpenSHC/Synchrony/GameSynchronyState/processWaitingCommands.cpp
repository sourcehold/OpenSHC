#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandState.hpp"

#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandScheduling;
    using Synchrony::GameCommandState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00489400
    // FUNCTION: STRONGHOLDCRUSADER 0x004892F0
    void GameSynchronyState::processWaitingCommands()
    {
        int _gameCommandID = this->selectDueGameCommands();
        if ((_gameCommandID) && (_gameCommandID = 0, 0 < this->selectedCommandsCount)) {
            int (*_selected)[2] = this->selectedGameCommands;
            while (_gameCommandID < this->selectedCommandsCount) {
                // process all commands that should have been executed by now.
                // Measured: indexing selectedGameCommands per iteration instead of walking
                // _selected costs the match, so the pointer stays.
                this->DAT_CurrentGameCommandID = (*_selected)[0];
                this->protocolInvokerPlayerID = this->translateMultiplayerIDsIntoPlayerIDs(
                    this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].senderPlayerHandle);
                this->DAT_GameCommandParam5 = 0;
                this->DAT_GameCommandParam4 = 0;
                this->DAT_GameCommandParam3 = 0;
                this->DAT_GameCommandParam2 = 0;
                this->DAT_GameCommandParam1 = 0;
                this->DAT_GameCommandParam0 = 0;
                this->DAT_CommandActionPlan = Synchrony::GCS_EXECUTE;
                this->DAT_CommandParameterOffset = 0;
                DAT_ProtocolDefinedData
                    .commandFunctions[this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].commandType]();
                ++_gameCommandID;
                this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].processingState = Synchrony::GCS_PROCESSED;
                ++_selected;
            }
        }
    }

}
}
