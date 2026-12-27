#include "../Buildings.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418080
    // FUNCTION: STRONGHOLDCRUSADER 0x00417FD0
    void Buildings::UpdateTunnel()
    {
        int const unitID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitRefID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        // the tunnel's tunneler: underground, or collapsing the tunnel behind it
        if (DAT_UnitsState.units[unitID].state.tunneler == Units::States::UST_TUNNELING
            || DAT_UnitsState.units[unitID].state.tunneler == Units::States::UST_COLLAPSING_TUNNEL
            || DAT_UnitsState.units[unitID].dying != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
            return;
        }
        if (DAT_UnitsState.units[unitID].state.tunneler != Units::States::UST_ENTERING_TUNNEL) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .TunnelAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            return;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        char const frame
            = (char)DAT_BuildingDefinedData
                  .TunnelAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
        if (frame == -1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_UnitsState.units[unitID].state.tunneler = Units::States::UST_TUNNELING;
            DAT_UnitsState.units[unitID].movementStatus = 2;
            return;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
        if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame == 10
                || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame == 25)
            && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_DIG2);
        }
    }

}
}
