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

    // FUNCTION: STRONGHOLDCRUSADER 0x00483850
    void Commands::SharePlayerName()
    {
        DAT_GameSynchronyState::instance.DAT_CommandSize = 16;
        DAT_GameSynchronyState::instance.DAT_GameCommandArray[DAT_GameSynchronyState::instance.DAT_CurrentGameCommandID]
            .time = 0;
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.currentPlayerSlotID,
                sizeof(DAT_GameSynchronyState::instance.currentPlayerSlotID),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_SomePlayerID,
                sizeof(DAT_GameSynchronyState::instance.DAT_SomePlayerID),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameCore::instance.lordIconUnk,
                sizeof(DAT_GameCore::instance.lordIconUnk), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameCore::instance.selectedLordTypeUnk,
                sizeof(DAT_GameCore::instance.selectedLordTypeUnk), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState::instance.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        int playerSlotID;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&playerSlotID, sizeof(playerSlotID),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int sourceSlotID;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&sourceSlotID, sizeof(sourceSlotID),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int lordIcon;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&lordIcon, sizeof(lordIcon),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int lordType;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&lordType, sizeof(lordType),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameCore::instance.lordIcons[playerSlotID] = lordIcon;
        DAT_GameCore::instance.selectedLordTypes[playerSlotID] = lordType;
        if (DAT_GameSynchronyState::instance.isHost) {
            if (playerSlotID != sourceSlotID) {
                DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerSlotID]
                    = DAT_GameSynchronyState::instance.DAT_CurrentPlayerFullIDArray2[sourceSlotID];
                strcpy(DAT_GameSynchronyState::instance.DAT_PlayerNames[playerSlotID],
                    DAT_GameSynchronyState::instance.playerNames2[sourceSlotID]);
            }
            DAT_GameSynchronyState::instance.somePlayerRelatedArray[playerSlotID] = 1;
            DAT_GameSynchronyState::instance.unknownPlayerInfo_01[sourceSlotID] = 1;
        }
        MACRO_CALL(OpenSHC::OS_Func::_memcpy)(
            DAT_TextureRenderCoreObject::instance.bitmapsFaces_0x94 + (playerSlotID + 19) * 66 * 64,
            DAT_TextureRenderCoreObject::instance.bitmapsFaces_0x94 + (sourceSlotID + 27) * 66 * 64,
            66 * 64 * sizeof(ushort));
        DAT_TextureRenderCoreObject::instance.bitmapFaceSizes[playerSlotID + 19] = 66 * 64 * sizeof(ushort);
    }

}
}
