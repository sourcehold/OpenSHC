#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465690
        // FUNCTION: STRONGHOLDCRUSADER 0x00465480
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_GatehouseOpenClose(int openOrClose)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_BuildingsState.menuSelectedBuildingID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = openOrClose;
            DAT_GameSynchronyState.DAT_GameCommandParam2
                = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].uid;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_OPEN_OR_CLOSE_GATE);
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].openOrCloseGateClick
                = openOrClose;
            if (openOrClose == 10) {
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_PORTCULLIS_DROP);
            }
            if (openOrClose == 11) {
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_PORTCULLIS_LIFT);
            }
        }

    }
}
}
