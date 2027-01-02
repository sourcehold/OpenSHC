// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/IO/Base64State.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00489E30
    void Commands::SubmitMSVMapIndexAndProperties()
    {
#ifdef UNICODE
        // the name has 1000 characters; the original reserves room for this many on its stack
        WCHAR saveName[2006];
#else
        char saveName[2008]; // the size of the original's buffer
        WCHAR wideName[2006]; // the size of the original's buffer
#endif
        // the map's name (1000 wide characters), its index, and the time and the units' hash of its save
        DAT_GameSynchronyState.DAT_CommandSize = 2012;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_GameCommandParam0]),
                2000, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_GameCommandParam0]),
                1000);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                sizeof(DAT_GameSynchronyState.DAT_GameCommandParam0),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            // the save of the map: its name with ".msv"
            _tcscpy(saveName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_GameCommandParam0]));
            // ".msv"
            _tcscat(saveName, TEXT(S__MSV_005A7498));
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, saveName);
            FilePackagerObj.readMapHeader(FALSE);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.savedMapTimeInTicks,
                sizeof(DAT_GameSynchronyState.savedMapTimeInTicks), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.savedUnitsCRC32Hash,
                sizeof(DAT_GameSynchronyState.savedUnitsCRC32Hash), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
#ifdef UNICODE
        // the save's name on this machine: the received name with ".msv"
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(saveName, 2000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideName, 2000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // the save's name on this machine: the received name, Base64 encoded, with ".msv"
        OpenSHC::IO::Base64State base64State;
        OpenSHC::IO::Base64EncodeInit(&base64State);
        DAT_LowLevelMemory.fillMemory_IntegerValue(1010, 0, saveName);
        OpenSHC::IO::Base64Encode((char*)wideName, wcslen(wideName) * sizeof(WCHAR), saveName, &base64State);
#endif
        int mapIndex;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapIndex, sizeof(mapIndex),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int mapTime;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapTime, sizeof(mapTime),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int unitsHash;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&unitsHash, sizeof(unitsHash),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState.isHost) {
            return;
        }
        // ".msv"
        _tcscat(saveName, TEXT(S__MSV_005A7498));
        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SAVES, saveName);
        // a client without the save, or with a save of another time or with other units, answers with the map's
        // index; the answer is written in both places (written once, it loses the match)
        if (!DAT_ResourceManager.doesFileOfActiveResourceExist()) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = mapIndex;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_MSV_MAP_INDEX);
            return;
        }
        FilePackagerObj.readMapHeader(FALSE);
        if (DAT_GameSynchronyState.savedMapTimeInTicks != mapTime
            || DAT_GameSynchronyState.savedUnitsCRC32Hash != unitsHash) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = mapIndex;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_MSV_MAP_INDEX);
        }
    }

}
}
