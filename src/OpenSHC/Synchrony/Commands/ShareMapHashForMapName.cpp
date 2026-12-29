// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048B7D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B6C0
    void Commands::ShareMapHashForMapName()
    {
        int mapHash;
        TCHAR mapName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
        // the map's name (1000 characters) and the hash of the map file
        DAT_GameSynchronyState.DAT_CommandSize = 1004;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0),
                TCHAR_BYTES(1000), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            _tcscpy(mapName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_GameSynchronyState.DAT_GameCommandParam0));
            // ".map"
            _tcscat(mapName, TEXT(S__MAP_005A2294));
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, mapName);
            mapHash = DAT_ResourceManager.fileHashFunctionByteByByte();
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapHash, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            // every other player still has to answer; empty slots and this machine's own count as having the map
            for (int slot = 1; slot < countof(DAT_GameSynchronyState.mapTransferStatePerPlayer); ++slot) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] == -1
                    || slot == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameSynchronyState.mapTransferStatePerPlayer[slot] = 2;
                } else {
                    DAT_GameSynchronyState.mapTransferStatePerPlayer[slot] = 0;
                }
            }
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(mapName, TCHAR_BYTES(1000),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&mapHash, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState.isHost) {
            return;
        }
        _tcscpy(DAT_GameSynchronyState.mapNameToReceive, mapName);
        // ".map"
        _tcscat(mapName, TEXT(S__MAP_005A2294));
        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, mapName);
        // a client whose own copy of the map hashes differently is asked to quit; one with the same map answers
        if (DAT_ResourceManager.fileHashFunctionByteByByte() != mapHash) {
            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 2000;
            DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_QUIT_DIALOG);
            return;
        }
        // parameter 0 is the flag StartSendingMapFile reads: this machine has the map
        DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_START_SENDING_MAP_FILE);
    }

}
}
