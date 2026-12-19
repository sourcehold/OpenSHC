#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandState.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandScheduling;
    using Synchrony::GameCommandState;

    // FUNCTION: STRONGHOLDCRUSADER 0x004800E0
    int GameSynchronyState::sendLongerDataSuchAsResync(GameCommandType commandCategory)
    {
        this->DAT_CurrentGameCommandID = this->DAT_GameCommandArrayIndex;
        // No sizeof fits: GameCommand::parameters is typed as a single undefined1
        // followed by padding_0xb[1261], so neither the field nor the struct gives the
        // 1260 bytes the original clears. Needs the parameter block typed in Ghidra.
        DAT_LowLevelMemory.fillMemory_ByteValue(
            1260, '\0', &this->DAT_GameCommandArray[this->DAT_GameCommandArrayIndex].parameters);
        this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].processingState = Synchrony::GCS_UNPROCESSED;
        this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].senderPlayerHandle = this->DPLAYX_PlayerHandle;
        this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].commandType = (undefined1)commandCategory;
        this->DAT_CommandActionPlan = Synchrony::GCS_SCHEDULE_AND_SEND;
        this->DAT_PlayerIDReceiver = 0;
        this->DAT_CommandParameterOffset = 0;
        DAT_ProtocolDefinedData
            .commandFunctions[this->DAT_GameCommandArray[this->DAT_CurrentGameCommandID].commandType]();
        this->DAT_CommandParameterOffset = 0;
        int _size = this->DAT_CommandSize;
        if (200 < this->DAT_CommandSize && (undefined1)commandCategory != Synchrony::GCT_SEND_RESYNC_LOGICALTILEMAP) {
            this->DAT_Packet.packet.commandProtocol = 125;
            this->DAT_Packet.prefixedPacket.packet.commandProtocol = (undefined1)commandCategory;
            DAT_LowLevelMemory.moveLowerThreeBytesIntoParam2(
                this->DAT_GameCommandArray + this->DAT_CurrentGameCommandID,
                &this->DAT_Packet.prefixedPacket.packet.time);
            _size = this->compressOrCreateLengthPrefixedPacketUnk(this->DAT_CommandSize,
                (char*)this->DAT_GameCommandFixedParameterLocation, this->DAT_Packet.prefixedPacket.packet.payload);
            ++_size;
        }
        this->clearGameCommandEntry(this->DAT_CurrentGameCommandID);
        return _size;
    }

}
}
