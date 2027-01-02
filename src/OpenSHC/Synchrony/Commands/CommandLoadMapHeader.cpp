#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00489C80
    void Commands::CommandLoadMapHeader()
    {
        dword mapChecksum;
#ifdef UNICODE
        // the name has 1000 characters; the original reserves room for this many on its stack
        WCHAR mapName[2006];
#else
        WCHAR wideMapName[1010];
#endif
        // the original's value (the language versions': the wide name, the checksum and the index)
        DAT_GameSynchronyState.DAT_CommandSize = TCHAR_BYTES(1000) + 8;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            // the map's name (1000 wide characters), its checksum and its index in the sender's map list
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0),
                2000, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideMapName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0),
                1000);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            mapChecksum = DAT_ResourceManager.getChecksumOfMapByName(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0));
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapChecksum, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
#ifdef UNICODE
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(mapName, 2000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char mapName[2008];
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(mapName, wideMapName, 1000);
#endif
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapChecksum, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int mapIndex;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapIndex, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // a client whose copy of the map differs tells the host so
        if (!DAT_GameSynchronyState.isHost && DAT_ResourceManager.getChecksumOfMapByName(mapName) != mapChecksum) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = mapIndex;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ACKNOLEDGE_MAP_EXISTENCE);
        }
    }

}
}
