#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048BA00
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B8F0
    void Commands::ShareMapPart()
    {
        int byteCount;
        char part[1024];
        // a part of the map file (1024 bytes), its length, and whether the receiver has to answer it
        DAT_GameSynchronyState.DAT_CommandSize = 1029;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        bool answerExpected = false;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            if (DAT_GameSynchronyState.mapSendingFileHandles[DAT_GameSynchronyState.DAT_GameCommandParam1] == NULL) {
                return;
            }
            // part -1 ends the transfer: an empty part with the length -1
            if (DAT_GameSynchronyState.DAT_GameCommandParam0 == -1) {
                OpenSHC::OS::_memset(part, 0, sizeof(part));
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(part, sizeof(part),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                // cleared again, as in the original (without this line the match is lost)
                answerExpected = false;
                byteCount = -1;
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&byteCount, sizeof(byteCount),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&answerExpected, sizeof(answerExpected),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                return;
            }
            byteCount = OpenSHC::OS::_fread(part, 1, sizeof(part),
                DAT_GameSynchronyState.mapSendingFileHandles[DAT_GameSynchronyState.DAT_GameCommandParam1]);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(part, sizeof(part),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&byteCount, sizeof(byteCount),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.mapSendingByteBufferAddress[DAT_GameSynchronyState.DAT_GameCommandParam1]
                += byteCount;
            DAT_GameSynchronyState.DAT_PlayerIDReceiver
                = DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.DAT_GameCommandParam1];
            // the receiver answers the last part and every tenth part, and the sender waits for that answer
            if (DAT_GameSynchronyState.mapSendingByteBufferAddress[DAT_GameSynchronyState.DAT_GameCommandParam1]
                >= DAT_GameSynchronyState.mapSendingFileSize) {
                answerExpected = true;
                OpenSHC::OS::_fclose(
                    DAT_GameSynchronyState.mapSendingFileHandles[DAT_GameSynchronyState.DAT_GameCommandParam1]);
                DAT_GameSynchronyState.mapSendingFileHandles[DAT_GameSynchronyState.DAT_GameCommandParam1] = NULL;
            } else if (DAT_GameSynchronyState.DAT_GameCommandParam0 % 10 == 9) {
                answerExpected = true;
            }
            if (answerExpected
                && DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.DAT_GameCommandParam1] != -1
                && DAT_GameSynchronyState.DAT_GameCommandParam1 != DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_GameSynchronyState.mapSendRequestStatePerPlayer[DAT_GameSynchronyState.DAT_GameCommandParam1] = 1;
            }
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&answerExpected, sizeof(answerExpected),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(part, sizeof(part),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&byteCount, sizeof(byteCount),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        bool receivedAnswerExpected;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&receivedAnswerExpected,
            sizeof(receivedAnswerExpected), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        answerExpected = receivedAnswerExpected;
        if (DAT_GameSynchronyState.FILEPTR_ReceivedMapFile != NULL) {
            if (byteCount >= 0) {
                OpenSHC::OS::_fwrite(part, 1, byteCount, DAT_GameSynchronyState.FILEPTR_ReceivedMapFile);
                DAT_GameSynchronyState.mapSendingByteBufferAddress[0] += byteCount;
            }
            // the file is complete, or the sender ended the transfer: the maps are read again
            if (DAT_GameSynchronyState.mapSendingByteBufferAddress[0] >= DAT_GameSynchronyState.mapSendingFileSize
                || byteCount == -1) {
                OpenSHC::OS::_fclose(DAT_GameSynchronyState.FILEPTR_ReceivedMapFile);
                DAT_GameSynchronyState.FILEPTR_ReceivedMapFile = NULL;
                DAT_GameSynchronyState.DAT_MapFileReceivingState = 0;
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                DAT_ResourceManager.loadMapHeaders(FALSE);
                DAT_GameSynchronyState.reparseMaps = TRUE;
            }
        }
        if (answerExpected) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ACKNOWLEDGE_OR_CANCEL_MAP_PART);
        }
    }

}
}
