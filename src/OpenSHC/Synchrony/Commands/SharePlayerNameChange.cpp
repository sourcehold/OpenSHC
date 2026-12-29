// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004855B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00485380
    void Commands::SharePlayerNameChange()
    {
#ifndef UNICODE
        WCHAR wideName[MAX_PATH];
#endif
        // the sender's name (250 wide characters), which the language versions keep wide
        DAT_GameSynchronyState.DAT_CommandSize = 500;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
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
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
#ifdef UNICODE
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.protocolInvokerPlayerID], 500,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 500,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(
            DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.protocolInvokerPlayerID], wideName, 250);
#endif
        _tcscpy(DAT_GameSynchronyState.finalResults.names[DAT_GameSynchronyState.protocolInvokerPlayerID],
            DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.protocolInvokerPlayerID]);
        // the chat lines that name the player get the new name
        for (int line = 0; line < countof(DAT_GameSynchronyState.DAT_ChatEventArray); ++line) {
            // compared with TRUE: the original tests the flag == 1
            if (DAT_GameSynchronyState.DAT_ChatEventArray[line].flag != TRUE) {
                continue;
            }
            if (DAT_GameSynchronyState.DAT_ChatEventArray[line].subjectPlayer
                == DAT_GameSynchronyState.protocolInvokerPlayerID) {
                _tcscpy(DAT_GameSynchronyState.DAT_ChatMessageSubjectPlayerNameArray[line],
                    DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.protocolInvokerPlayerID]);
            }
            if (DAT_GameSynchronyState.DAT_ChatEventArray[line].objectPlayer
                == DAT_GameSynchronyState.protocolInvokerPlayerID) {
                _tcscpy(DAT_GameSynchronyState.DAT_ChatMessageObjectPlayerNameArray[line],
                    DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.protocolInvokerPlayerID]);
            }
        }
    }

}
}
