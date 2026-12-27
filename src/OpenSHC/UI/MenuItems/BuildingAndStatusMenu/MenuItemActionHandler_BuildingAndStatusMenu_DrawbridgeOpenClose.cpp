#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465570
        // FUNCTION: STRONGHOLDCRUSADER 0x00465360
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_DrawbridgeOpenClose(int openOrClose)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_BuildingsState.menuSelectedBuildingID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = openOrClose;
            DAT_GameSynchronyState.DAT_GameCommandParam2
                = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].uid;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_OPEN_OR_CLOSE_DRAWBRIDGE);
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gateOpenOrCloseClick
                = openOrClose;
        }

    }
}
}
