#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB5F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB3A0
    BOOLEnum AICState::aiRequiresExtraOxtethers(int playerID)
    {
        int quarryID
            = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, OpenSHC::Map::Buildings::BT_QUARRY);
        int highestQuarryID = 0;
        int highestStonePerTether = 0;
        if (DAT_BuildingsState.countBuildingsForPlayer(playerID, OpenSHC::Map::Buildings::BT_OXTETHER, TRUE)
            >= AOXT_MAX_OXTETHERS)
            return FALSE;

        DAT_GameState.playerDataArray[playerID].oxTetherTargetQuarryID = 0;
        for (; quarryID != 0; quarryID = DAT_BuildingsState.findNextBuildingForPlayerAndType(
                                  playerID, OpenSHC::Map::Buildings::BT_QUARRY, quarryID)) {
            int const stone = DAT_BuildingsState.buildings[DAT_BuildingsState.buildings[quarryID].quarryStockpileID]
                                  .resources[Game::Resources::RT_STONE];
            int tetherCount = 0;
            for (int i = 0; i < countof(DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers); i++) {
                int const tetherID = DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers[i];
                if (tetherID == 0)
                    continue;
                if (DAT_BuildingsState.buildings[tetherID].buildingType == OpenSHC::Map::Buildings::BT_OXTETHER
                    && DAT_BuildingsState.buildings[tetherID].oxtetherLinkedQuarryID == quarryID)
                    tetherCount++;
                else
                    DAT_BuildingsState.buildings[quarryID].quarryLinkedOxTethers[i] = 0;
            }

            if (tetherCount <= 0) {
                DAT_GameState.playerDataArray[playerID].oxTetherTargetQuarryID = quarryID;
                return TRUE;
            }
            if (stone / tetherCount > highestStonePerTether) {
                highestQuarryID = quarryID;
                highestStonePerTether = stone / tetherCount;
            }
        }

        if (highestStonePerTether > AOXT_STONE_PER_TETHER) {
            DAT_GameState.playerDataArray[playerID].oxTetherTargetQuarryID = highestQuarryID;
            return TRUE;
        }
        return FALSE;
    }

}
}
