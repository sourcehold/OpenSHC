// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/ProgressBarBox.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/IO/Base64State.hpp"
#include "OpenSHC/IO/Enums/BitmapConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::IO::Enums::BC_FACE_HEIGHT;
    using OpenSHC::IO::Enums::BC_FACE_SIZE;
    using OpenSHC::IO::Enums::BC_FACE_WIDTH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00489BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x00489AC0
    void Commands::ShareMultiplayerSaveToLoad()
    {
        OpenSHC::IO::Base64State base64State;
        WCHAR wideName[36]; // the size of the original's buffer
        // the short map name (33 wide characters)
        DAT_GameSynchronyState.DAT_CommandSize = 66;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideName, DAT_GameSynchronyState.shortMapName, 33);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        // the language versions keep the name wide, and as it came: host and client read it the same way, in
        // arms of their own
#ifdef UNICODE
        if (DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        } else {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.shortMapName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        }
#else
        if (DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.shortMapName, wideName, 1000);
        } else {
            // a client keeps the name Base64 encoded
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 66,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            OpenSHC::IO::Base64EncodeInit(&base64State);
            DAT_LowLevelMemory.fillMemory_IntegerValue(
                sizeof(DAT_GameSynchronyState.shortMapName), 0, DAT_GameSynchronyState.shortMapName);
            OpenSHC::IO::Base64Encode(
                (char*)wideName, wcslen(wideName) * sizeof(WCHAR), DAT_GameSynchronyState.shortMapName, &base64State);
        }
#endif
        // the players' IDs and names get a second copy
        for (int slot = 1; slot < countof(DAT_GameSynchronyState.DAT_CurrentPlayerFullIDArray2); ++slot) {
            DAT_GameSynchronyState.DAT_CurrentPlayerFullIDArray2[slot]
                = DAT_GameSynchronyState.currentPlayerFullIDArray[slot];
            _tcscpy(DAT_GameSynchronyState.playerNames2[slot], DAT_GameSynchronyState.DAT_PlayerNames[slot]);
        }
        // and so do the eight players' faces (they follow the 20 lords' faces)
        OpenSHC::OS::_memcpy(DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + 28 * BC_FACE_HEIGHT * BC_FACE_WIDTH,
            DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + 20 * BC_FACE_HEIGHT * BC_FACE_WIDTH, 8 * BC_FACE_SIZE);
        DAT_GameSynchronyState.snapshotPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
        DAT_GameSynchronyState.clearChatEvents();
        DAT_GameSynchronyState.setSessionDescription();
        OpenSHC::UI::MenuItems::ProgressBarBox::LoadGameWithProgressBar();
        DAT_GameSynchronyState.lobbyStateReceived = 0;
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_PLAYER_NAME);
    }

}
}
