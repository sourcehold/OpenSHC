#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00483A80
    // FUNCTION: STRONGHOLDCRUSADER 0x00483850
    void Commands::SharePlayerName()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 16;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.currentPlayerSlotID,
                sizeof(DAT_GameSynchronyState.currentPlayerSlotID), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.snapshotPlayerSlotID,
                sizeof(DAT_GameSynchronyState.snapshotPlayerSlotID),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.lordIcon,
                sizeof(DAT_GameCore.lordIcon), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.selectedLordType,
                sizeof(DAT_GameCore.selectedLordType), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        int playerSlotID;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&playerSlotID, sizeof(playerSlotID),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int sourceSlotID;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&sourceSlotID, sizeof(sourceSlotID),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int lordIcon;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&lordIcon, sizeof(lordIcon),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int lordType;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&lordType, sizeof(lordType),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameCore.lordIcons[playerSlotID] = lordIcon;
        DAT_GameCore.selectedLordTypes[playerSlotID] = lordType;
        if (DAT_GameSynchronyState.isHost) {
            if (playerSlotID != sourceSlotID) {
                DAT_GameSynchronyState.currentPlayerFullIDArray[playerSlotID]
                    = DAT_GameSynchronyState.DAT_CurrentPlayerFullIDArray2[sourceSlotID];
                _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[playerSlotID],
                    DAT_GameSynchronyState.playerNames2[sourceSlotID]);
            }
            DAT_GameSynchronyState.isSlotClaimed[playerSlotID] = 1;
            DAT_GameSynchronyState.isSnapshotSlotClaimed[sourceSlotID] = 1;
        }
        OpenSHC::OS::_memcpy(DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + (playerSlotID + 19) * 66 * 64,
            DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + (sourceSlotID + 27) * 66 * 64, 66 * 64 * sizeof(ushort));
        DAT_TextureRenderCoreObject.bitmapFaceSizes[playerSlotID + 19] = 66 * 64 * sizeof(ushort);
    }

}
}
