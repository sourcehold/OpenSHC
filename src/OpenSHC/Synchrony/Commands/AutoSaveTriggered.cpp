#include "../Commands.func.hpp"

#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/ProgressBarBox.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/IO/Base64State.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00489990
    // FUNCTION: STRONGHOLDCRUSADER 0x00489880
    void Commands::AutoSaveTriggered()
    {
        WCHAR wideName[36]; // the size of the original's buffer
        // the save's time, the hash of its units, whether the game is being saved (one byte), and the short map name
        // (33 wide characters)
        DAT_GameSynchronyState.DAT_CommandSize = 75;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                sizeof(DAT_GameSynchronyState.DAT_GameCommandParam0),
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                sizeof(DAT_GameSynchronyState.DAT_GameCommandParam1),
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideName, DAT_GameSynchronyState.shortMapName, 33);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            // every other player still has to answer; empty slots and this machine's own count as answered
            for (int slot = 1; slot < countof(DAT_GameSynchronyState.announcementReceivedByPlayer); ++slot) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] == -1
                    || slot == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameSynchronyState.announcementReceivedByPlayer[slot] = 1;
                } else {
                    DAT_GameSynchronyState.announcementReceivedByPlayer[slot] = 0;
                }
            }
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
            sizeof(DAT_GameSynchronyState.DAT_GameCommandParam0), OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
            sizeof(DAT_GameSynchronyState.DAT_GameCommandParam1), OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char isSaving;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&isSaving, sizeof(isSaving),
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam2 = isSaving;
        // the language versions keep the name wide, and as it came
#ifdef UNICODE
        // host and client still in arms of their own, the same now (one call: the save of esi moves up)
        if (DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        } else {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        }
#else
        if (DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.shortMapName, wideName, 1000);
        } else {
            // a client keeps the name Base64 encoded
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            OpenSHC::IO::Base64State base64State;
            OpenSHC::IO::Base64EncodeInit(&base64State);
            DAT_LowLevelMemory.fillMemory_IntegerValue(
                sizeof(DAT_GameSynchronyState.shortMapName), 0, DAT_GameSynchronyState.shortMapName);
            OpenSHC::IO::Base64Encode(
                (char*)wideName, wcslen(wideName) * sizeof(WCHAR), DAT_GameSynchronyState.shortMapName, &base64State);
        }
#endif
        DAT_GameSynchronyState.savedMapTimeInTicks = DAT_GameSynchronyState.DAT_GameCommandParam0;
        DAT_GameSynchronyState.savedUnitsCRC32Hash = DAT_GameSynchronyState.DAT_GameCommandParam1;
        OpenSHC::UI::MenuItems::ProgressBarBox::ShowProgressBarSaveLoadDialog(
            DAT_GameSynchronyState.DAT_GameCommandParam2);
        DAT_GameSynchronyState.lastAutoSaveTime = timeGetTime();
        DAT_GameSynchronyState.isSaveInProgress = 1;
        // a client announces its save; the host waits for the announcements
        if (!DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.isAnnouncementPending = 1;
            return;
        }
        DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
        DAT_GameSynchronyState.announcementReceivedBool = FALSE;
    }

}
}
