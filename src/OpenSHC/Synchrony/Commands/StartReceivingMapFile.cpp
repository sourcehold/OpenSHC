// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485EF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00485CC0
    void Commands::StartReceivingMapFile()
    {
        TCHAR mapName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
        // the map's name (1000 characters) and the file's size
        DAT_GameSynchronyState.DAT_CommandSize = TCHAR_BYTES(1000) + 4;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0),
                TCHAR_BYTES(1000), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.mapSendingFileSize, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            // the sender makes the map file the active resource, and the command goes to one player only
            _tcscpy(mapName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0));
            // ".map"
            _tcscat(mapName, TEXT(S__MAP_005A2294));
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, mapName);
            DAT_GameSynchronyState.DAT_PlayerIDReceiver
                = DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.DAT_GameCommandParam1];
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(mapName, TCHAR_BYTES(1000),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.mapSendingFileSize, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState.isHost) {
            return;
        }
        // the receiver opens the map file for writing and shows the progress dialog
        // ".map"
        _tcscat(mapName, TEXT(S__MAP_005A2294));
        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, mapName);
#ifdef UNICODE
        // "wb"
        DAT_GameSynchronyState.FILEPTR_ReceivedMapFile
            = OpenSHC::OS::_fopen(DAT_ResourceManager.getFileNameOfCurrentActiveResource(), s_wb_005a5510);
#else
        char* const fileName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        // "wb"
        DAT_GameSynchronyState.FILEPTR_ReceivedMapFile = OpenSHC::OS::_fopen(fileName, s_wb_005a5510);
#endif
        DAT_GameSynchronyState.DAT_MapFileReceivingState = 2;
        DAT_GameSynchronyState.mapSendingByteBufferAddress[0] = 0;
        DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_RECEIVE_MAP_FROM, FALSE);
    }

}
}
