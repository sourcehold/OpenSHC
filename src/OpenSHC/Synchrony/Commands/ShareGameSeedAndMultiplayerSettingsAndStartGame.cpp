#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00480B50
    // FUNCTION: STRONGHOLDCRUSADER 0x00480980
    void Commands::ShareGameSeedAndMultiplayerSettingsAndStartGame()
    {
        WCHAR wideMapName[1002];
        // the random seed, the autosave interval, the game speed and the map's name (1000 wide characters)
        DAT_GameSynchronyState.DAT_CommandSize = 2012;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.seed, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.skirmishGameSpeedLevel, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            // the map index sum is relative + scroll offset here (the other order loses the match)
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                        + DAT_GameSynchronyState.DAT_MapSelectionScrollOffset]),
                2000, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#else
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideMapName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                        + DAT_GameSynchronyState.DAT_MapSelectionScrollOffset]),
                1000);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.seed, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            &DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.skirmishGameSpeedLevel, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#ifdef UNICODE
        // the language versions read only the first half of the wide name's 2000 bytes back
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.mapName, 1000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.mapName, wideMapName, 1000);
#endif
        DAT_GameSynchronyState.setSessionDescription();
        OpenSHC::UI::Actions::LaunchSkirmishGame(0);
    }

}
}
