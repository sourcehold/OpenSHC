#include "../Commands.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048A620
    // FUNCTION: STRONGHOLDCRUSADER 0x0048A510
    void Commands::SendResyncMapAndTimeState()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        // the part's number and one part of the data, 14566 bytes at most
        DAT_GameSynchronyState.DAT_CommandSize = 4 + OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES;
        // parts 0 to 17 are the map and time state from syncedStateBase on, part 18 is its last 16 bytes and part 19
        // is the AIV state's map info, with the original's unit limit; OPENSHC_MAP_AND_TIME_SYNC_PARTS is the 18
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            if (DAT_GameSynchronyState.DAT_GameCommandParam0 < OPENSHC_MAP_AND_TIME_SYNC_PARTS) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    (char*)&DAT_GameState.mapAndTime.syncedStateBase
                        + DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES,
                    OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            } else if (DAT_GameSynchronyState.DAT_GameCommandParam0 == OPENSHC_MAP_AND_TIME_SYNC_PARTS) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    (char*)&DAT_GameState.mapAndTime.syncedStateBase
                        + DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES,
                    OPENSHC_MAP_AND_TIME_SYNC_LAST_PART_BYTES, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            } else if (DAT_GameSynchronyState.DAT_GameCommandParam0 == OPENSHC_MAP_AND_TIME_SYNC_PARTS + 1) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_AIVState.mapExtraInfo,
                    sizeof(DAT_AIVState.mapExtraInfo), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            return;
        }
        // only the clients take the host's copy
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.isHost) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // the text names the part by its offset in the map and time state; nothing reads it
        char partName[1000];
        if (DAT_GameSynchronyState.DAT_GameCommandParam0 < OPENSHC_MAP_AND_TIME_SYNC_PARTS) {
            // "Glob %d"
            OpenSHC::OS::_sprintf(partName, s_Glob__d_005a74a0,
                DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES
                    + offsetof(OpenSHC::Game::State::MapAndTimeState, syncedStateBase));
            OpenSHC::Synchrony::Commands::MemCopyFromParameter((char*)&DAT_GameState.mapAndTime.syncedStateBase
                    + DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES,
                OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES, DAT_GameSynchronyState.DAT_GameCommandParam0);
        } else if (DAT_GameSynchronyState.DAT_GameCommandParam0 == OPENSHC_MAP_AND_TIME_SYNC_PARTS) {
            // "Glob %d"
            OpenSHC::OS::_sprintf(partName, s_Glob__d_005a74a0,
                DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES
                    + offsetof(OpenSHC::Game::State::MapAndTimeState, syncedStateBase));
            OpenSHC::Synchrony::Commands::MemCopyFromParameter((char*)&DAT_GameState.mapAndTime.syncedStateBase
                    + DAT_GameSynchronyState.DAT_GameCommandParam0 * OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES,
                OPENSHC_MAP_AND_TIME_SYNC_LAST_PART_BYTES, DAT_GameSynchronyState.DAT_GameCommandParam0);
        } else if (DAT_GameSynchronyState.DAT_GameCommandParam0 == OPENSHC_MAP_AND_TIME_SYNC_PARTS + 1) {
            OpenSHC::Synchrony::Commands::MemCopyFromParameter((char*)&DAT_AIVState.mapExtraInfo,
                sizeof(DAT_AIVState.mapExtraInfo), DAT_GameSynchronyState.DAT_GameCommandParam0);
        }
    }

}
}
