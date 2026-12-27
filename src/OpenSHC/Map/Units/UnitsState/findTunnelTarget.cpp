#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537B20
        // FUNCTION: STRONGHOLDCRUSADER 0x00537700
        BOOLEnum UnitsState::findTunnelTarget(int originBuildingID, int targetPlayer)
        {
            if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter < 0) {
                return FALSE;
            }
            int _distance;
            if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 0) {
                _distance = TUSD_ATTEMPT_1;
            } else if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 1) {
                _distance = TUSD_ATTEMPT_2;
            } else if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 2) {
                _distance = TUSD_ATTEMPT_3;
            } else if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 3) {
                _distance = TUSD_ATTEMPT_4;
            } else if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 4) {
                _distance = TUSD_ATTEMPT_5;
            } else if (DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter <= 5) {
                _distance = TUSD_ATTEMPT_6;
            } else {
                DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter = -1;
                return FALSE;
            }
            if ((DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter & 1) != 0) {
                DAT_BuildingsState.buildings[originBuildingID].defensePointX
                    = DAT_BuildingsState.buildings[originBuildingID].x - 1;
                DAT_BuildingsState.buildings[originBuildingID].defensePointY
                    = DAT_BuildingsState.buildings[originBuildingID].y;
            } else {
                DAT_BuildingsState.buildings[originBuildingID].defensePointX
                    = DAT_BuildingsState.buildings[originBuildingID].x;
                DAT_BuildingsState.buildings[originBuildingID].defensePointY
                    = DAT_BuildingsState.buildings[originBuildingID].y - 1;
            }
            ++DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter;
            DAT_PathFindingState.algTunnelerFindTarget(DAT_BuildingsState.buildings[originBuildingID].owner,
                targetPlayer, _distance, DAT_BuildingsState.buildings[originBuildingID].defensePointX,
                DAT_BuildingsState.buildings[originBuildingID].defensePointY);
            if (DAT_PathFindingState.ALG_TargetTile == 0) {
                return FALSE;
            }
            DAT_BuildingsState.buildings[originBuildingID].tunnelerCounter = -1;
            return TRUE;
        }

    }
}
}
