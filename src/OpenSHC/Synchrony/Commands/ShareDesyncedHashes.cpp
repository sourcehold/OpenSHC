#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00482E50
    // FUNCTION: STRONGHOLDCRUSADER 0x00482C80
    void Commands::ShareDesyncedHashes()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 0;
        if (DAT_GameSynchronyState.sharedDesyncFlags[0] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize = sizeof(DAT_GameSynchronyState.HASH_Units[0]);
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[1] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 8000;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[2] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 8000;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[3] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += sizeof(DAT_GameSynchronyState.HASH_Tribes[0]);
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[4] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 36;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[5] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += sizeof(DAT_GameSynchronyState.HASH_Section1023[0]);
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[6] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 15360;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[7] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += sizeof(DAT_GameSynchronyState.HASH_Entities[0]);
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[8] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 640;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[9] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 800;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[10] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 160;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[12] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 36;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[13] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 320;
        }
        if (DAT_GameSynchronyState.sharedDesyncFlags[11] != 0) {
            DAT_GameSynchronyState.DAT_CommandSize += 160;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            if (DAT_GameSynchronyState.sharedDesyncFlags[0] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Units + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Units[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[1] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Buildings + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Buildings[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[2] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Trees + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Trees[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[3] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Tribes + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Tribes[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[4] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_PlayerDatas + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_PlayerDatas[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[5] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Section1023 + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Section1023[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[6] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_LogicalTileMap + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_LogicalTileMap[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[7] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Entities[DAT_GameSynchronyState.currentPlayerSlotID] + 25,
                    sizeof(DAT_GameSynchronyState.HASH_Entities[0]) - 25 * sizeof(int),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[8] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Moats + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Moats[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[9] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_ClimbData + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_ClimbData[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[10] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_PitchDitches + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_PitchDitches[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[12] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_AIVS + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_AIVS[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[13] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_HeatMaps + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_HeatMaps[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[11] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Unknown2 + DAT_GameSynchronyState.currentPlayerSlotID,
                    sizeof(DAT_GameSynchronyState.HASH_Unknown2[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
        } else if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE) {
            if (DAT_GameSynchronyState.sharedDesyncFlags[0] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Units + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Units[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[1] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Buildings + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Buildings[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[2] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Trees + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Trees[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[3] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Tribes + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Tribes[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[4] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_PlayerDatas + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_PlayerDatas[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[5] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Section1023 + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Section1023[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[6] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_LogicalTileMap + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_LogicalTileMap[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[7] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Entities[DAT_GameSynchronyState.protocolInvokerPlayerID] + 25,
                    sizeof(DAT_GameSynchronyState.HASH_Entities[0]) - 25 * sizeof(int),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[8] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Moats + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Moats[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[9] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_ClimbData + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_ClimbData[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[10] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_PitchDitches + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_PitchDitches[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[12] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_AIVS + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_AIVS[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[13] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_HeatMaps + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_HeatMaps[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.sharedDesyncFlags[11] != 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_GameSynchronyState.HASH_Unknown2 + DAT_GameSynchronyState.protocolInvokerPlayerID,
                    sizeof(DAT_GameSynchronyState.HASH_Unknown2[0]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
            if (DAT_GameSynchronyState.isHost) {
                DAT_GameSynchronyState.resyncStagePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 1;
                DAT_GameSynchronyState.announcementReceivedBool = TRUE;
                DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            }
            DAT_GameSynchronyState.currentPacketTotalSize = 0;
            DAT_GameSynchronyState.resyncTransferTotalSize = 0;
            return;
        }
    }

}
}
