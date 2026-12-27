#include "../InGameMenuIcons.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"

#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B66A0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B6530
        void InGameMenuIcons::MenuItemActionHandler_InGameMenu_MapEventIcon(int unused)
        {
            DAT_ViewportRenderState.focusOnCoordinate(
                DAT_MinimapViewState.spawnMomentX[0], DAT_MinimapViewState.spawnMomentY[0]);
            for (int eventIndex = 1; eventIndex < DAT_MinimapViewState.spawnMomentCount; ++eventIndex) {
                DAT_MinimapViewState.spawnMomentX[eventIndex - 1] = DAT_MinimapViewState.spawnMomentX[eventIndex];
                DAT_MinimapViewState.spawnMomentY[eventIndex - 1] = DAT_MinimapViewState.spawnMomentY[eventIndex];
                DAT_MinimapViewState.spawnMoment[eventIndex - 1] = DAT_MinimapViewState.spawnMoment[eventIndex];
            }
            --DAT_MinimapViewState.spawnMomentCount;
        }

    }
}
}
