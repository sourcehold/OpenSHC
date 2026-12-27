#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Synchrony::GameCommandType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00511C40
    // FUNCTION: STRONGHOLDCRUSADER 0x005118C0
    void WallAndPitchState::confirmAndQueueDestructionCommand()
    {
        if (this->countdown != 0) {
            this->countdown += 1;
            this->updateDestructionConfirmationCountdown();
            if (this->countdown != 0) {
                switch (this->state) {
                case 0: {
                    int id = this->id;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = id;
                    int const uid = DAT_BuildingsState.buildings[id].uid;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = QDRF_REFUND_PERCENT;
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = uid;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_DESTROY_BUILDING);
                    break;
                }
                case 1: {
                    int id = this->id;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = id;
                    DAT_GameSynchronyState.queueCommand((GameCommandType)75);
                    break;
                }
                case 2: {
                    int id = this->id;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 2;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = id;
                    DAT_GameSynchronyState.queueCommand((GameCommandType)75);
                    break;
                }
                case 3: {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = this->index;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = this->counter;
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = this->flag;
                    DAT_GameSynchronyState.DAT_GameCommandParam3 = 3;
                    DAT_GameSynchronyState.queueCommand((GameCommandType)76);
                    break;
                }
                case 4: {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = this->index;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = this->counter;
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = this->flag;
                    DAT_GameSynchronyState.DAT_GameCommandParam3 = 4;
                    DAT_GameSynchronyState.queueCommand((GameCommandType)76);
                    break;
                }
                }
            }
        }
        this->countdown = 0;
        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
    }

}
}
