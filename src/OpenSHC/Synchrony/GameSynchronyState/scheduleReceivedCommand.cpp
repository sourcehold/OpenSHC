#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandState.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004803E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00480210
    void GameSynchronyState::scheduleReceivedCommand(
        char commandCategory, DWORD dxPlayerHandle, dword time, void* address)
    {
        if (this->DAT_GameCommandArrayIndex < countof(this->DAT_GameCommandArray)) {
            if (commandCategory == 77) {
                DAT_GameSynchronyState.farAheadGameSpeed += 40;
                uint const playerID = this->translateMultiplayerIDsIntoPlayerIDs(dxPlayerHandle);
                if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                    this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].time = DAT_GameCore.mapTimeInTicks + 1;
                }
            }
            if (time) {
                if ((int)time <= (int)DAT_GameCore.mapTimeInTicks) {
                    this->lateCommandPenalty += 2;
                } else {
                    if ((int)(time - DAT_GameCore.mapTimeInTicks)
                        < (int)this->DAT_LagIndicatorPerPlayer[this->currentPlayerSlotID]) {
                        this->DAT_LagIndicatorPerPlayer[this->currentPlayerSlotID]
                            = (short)time - (short)DAT_GameCore.mapTimeInTicks;
                    }
                }
            }
            this->DAT_CurrentGameCommandID = this->DAT_GameCommandArrayIndex;
            DAT_LowLevelMemory.fillMemory_ByteValue(OPENSHC_GAME_COMMAND_PARAMETERS_SIZE, 0,
                &this->DAT_GameCommandArray[this->DAT_GameCommandArrayIndex].parameters);
            this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].processingState = Synchrony::GCS_UNPROCESSED;
            this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].senderPlayerHandle = dxPlayerHandle;
            this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].commandType = commandCategory;
            this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].time = time;
            this->DAT_CommandParameterOffset = 0;
            this->DAT_CommandActionPlan = Synchrony::GCS_SCHEDULE_RECEIVED_COMMAND;
            ((void (*)())DAT_ProtocolDefinedData
                    .commandFunctions[this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].commandType])();
            if (0 < (int)this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].time) {
                DAT_LowLevelMemory.copyData(this->DAT_CommandSize, address,
                    &this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].parameters);
                this->DAT_GameCommandArrayIndex++;
                if (this->DAT_GameCommandArrayIndex >= countof(this->DAT_GameCommandArray)) {
                    this->DAT_GameCommandArrayIndex = 0;
                }
            } else {
                DAT_LowLevelMemory.copyData(
                    this->DAT_CommandSize, address, (void*)this->DAT_GameCommandFixedParameterLocation);
                Synchrony::GameCommand* command = &this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID];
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
                ((void (*)())DAT_ProtocolDefinedData.commandFunctions[command->commandType])();
                this->clearGameCommandEntry(this->DAT_CurrentGameCommandID);
            }
        }
    }

}
}
