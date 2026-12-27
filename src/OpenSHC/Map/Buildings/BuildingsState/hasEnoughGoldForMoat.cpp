#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040CAD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040CAC0
        BOOLEnum BuildingsState::hasEnoughGoldForMoat()
        {
            int gold;
            int stone;
            this->getBuildingCost(Map::M_MAPPER_MOAT, &stone, &gold);
            int const playerID = DAT_GameSynchronyState.currentPlayerSlotID;
            return DAT_GameState.playerDataArray[playerID].startResources[Game::Resources::RT_GOLD]
                >= ((int)DAT_TileMapState.moatTileCount - DAT_GameState.playerDataArray[playerID].moatTileCount + 1)
                * gold;
        }

    }
}
}
