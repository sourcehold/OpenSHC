#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004900E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048FFD0
    void Commands::HostRemoveAIPlayerBySlotID()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if ((DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE)
            && (!DAT_GameSynchronyState.isHost)) {
            int readBuffer;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_GameSynchronyState.currentAIArray[readBuffer] = 0;
            OpenSHC::UI::MenuItems::LobbyMenu::RemovePositionOfPlayer(readBuffer);
            DAT_GameSynchronyState.reorderTeamsAndPositions();
        }
    }

}
}
