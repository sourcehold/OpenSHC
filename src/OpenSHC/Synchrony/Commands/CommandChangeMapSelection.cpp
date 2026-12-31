#include "../Commands.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00483290
    void Commands::CommandChangeMapSelection()
    {
        int selectionIndex;
        WCHAR wideMapName[1002];
        // the selected row of the map list and the map's name (1000 wide characters)
        DAT_GameSynchronyState.DAT_CommandSize = 2004;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            selectionIndex = DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&selectionIndex, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#ifdef UNICODE
            // One call per arm: the original tests the index behind the pushes of the last arguments
            if (selectionIndex < 0) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(0), 2000,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            } else {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                        DAT_MenuTextInputState.DAT_ArrayOfMapIndices[selectionIndex]),
                    2000, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
#else
            int mapIndex;
            if (selectionIndex < 0) {
                mapIndex = 0;
            } else {
                mapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[selectionIndex];
            }
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(
                wideMapName, DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(mapIndex), 1000);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
#endif
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&selectionIndex, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // a skirmish trail game keeps its own map name; compared with TRUE: the original tests isSkirmishTrail == 1
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
            || DAT_GameCore.isSkirmishTrail != TRUE) {
#ifdef UNICODE
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.mapName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
#else
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(wideMapName, 2000,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(DAT_GameSynchronyState.mapName, wideMapName, 1000);
#endif
        }
        if (selectionIndex < 0) {
            TCHAR_CLEAR(DAT_GameSynchronyState.mapName);
        }
        OpenSHC::UI::MenuItems::LobbyMenu::DisplayMapDescriptionAndAllocatePlayersToSlots();
        DAT_GameSynchronyState.skirmishRelated1 = -1;
    }

}
}
