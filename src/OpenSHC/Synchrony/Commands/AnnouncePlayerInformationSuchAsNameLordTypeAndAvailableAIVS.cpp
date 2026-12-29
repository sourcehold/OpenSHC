// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004808E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00480710
    void Commands::AnnouncePlayerInformationSuchAsNameLordTypeAndAvailableAIVS()
    {
        WCHAR wideName[500]; // the size of the original's buffer
        // the sender's slot, lord icon and lord type, the name (250 wide characters) and which AIV files it has
        DAT_GameSynchronyState.DAT_CommandSize = 592;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.currentPlayerSlotID,
                sizeof(DAT_GameSynchronyState.currentPlayerSlotID), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.lordIcon,
                sizeof(DAT_GameCore.lordIcon), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.selectedLordType,
                sizeof(DAT_GameCore.selectedLordType), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_ZERO), 500,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
                wideName, DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_ZERO), 250);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 500,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_AIVState.aivFileAvailabilityPerAIArray,
                sizeof(DAT_AIVState.aivFileAvailabilityPerAIArray), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        int senderSlot;
        int lordIcon;
        int lordType;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&senderSlot, sizeof(senderSlot),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&lordIcon, sizeof(lordIcon),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&lordType, sizeof(lordType),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (senderSlot == 0) {
            return;
        }
#ifdef UNICODE
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            DAT_GameSynchronyState.DAT_PlayerNames[senderSlot], 500,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 500,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(
            DAT_GameSynchronyState.DAT_PlayerNames[senderSlot], wideName, 250);
#endif
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            DAT_GameSynchronyState.DAT_ReceivedAIVFileAvailabilityPerAIArray[senderSlot],
            sizeof(DAT_GameSynchronyState.DAT_ReceivedAIVFileAvailabilityPerAIArray[senderSlot]),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        _tcscpy(
            DAT_GameSynchronyState.finalResults.names[senderSlot], DAT_GameSynchronyState.DAT_PlayerNames[senderSlot]);
        DAT_GameSynchronyState.isIncludedPlayer[senderSlot] = TRUE;
        // this machine's own name is refreshed too
        _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.currentPlayerSlotID],
            DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_ZERO));
        _tcscpy(DAT_GameSynchronyState.finalResults.names[DAT_GameSynchronyState.currentPlayerSlotID],
            DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.currentPlayerSlotID]);
        DAT_GameCore.lordIcons[senderSlot] = lordIcon;
        DAT_GameCore.selectedLordTypes[senderSlot] = lordType;
        if (DAT_GameSynchronyState.isHost) {
            DAT_AIVState.hostChecksLobbyAIVAvailability();
        }
    }

}
}
