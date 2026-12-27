#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CBAE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB890
    BOOLEnum AICState::tryDestroyWoodcutterHut(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL) {
            return FALSE;
        }

        int buildingID;
        if (DAT_AIVState.mapExtraInfo.totalWoodAvailable <= 0) {
            buildingID
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_WOODCUTTERSHUT);
        } else {
            if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_WOOD]
                <= AIDM_WOODCUTTER_MIN_WOOD) {
                return FALSE;
            }
            if (DAT_GameState.playerDataArray[playerID].noLabourerBuildingCount < AIDM_WOODCUTTER_MIN_IDLE_BUILDINGS) {
                return FALSE;
            }
            if (DAT_GameState.playerDataArray[playerID].longestWoodcutterPathLength < AIDM_WOODCUTTER_MIN_PATH_LENGTH) {
                return FALSE;
            }
            buildingID = DAT_GameState.playerDataArray[playerID].longestWoodcutterPathBuildingID;
        }

        if (buildingID != 0) {
            DAT_AIVState.resetCountdownInHeatMap(
                DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y);
            DAT_BuildingsState.giveBackResourceForDestroyedBuilding(buildingID, playerID, AIDM_REFUND_PERCENTAGE);
            DAT_BuildingsState.destroyBuilding(buildingID);
            return TRUE;
        }
        return FALSE;
    }
}
}
