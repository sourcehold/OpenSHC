#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004580B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00457E80
    int GameStateStructures::getWallTilesThatCanBeBuilt(int playerID, int wallMaterial)
    {
        int wallTiles = 0;
        if (!DAT_GameCore.solitaryAllBuildingsAreFree && DAT_GameCore.gameMode_2 != GM_EDITOR) {
            if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
                return this->playerDataArray[playerID].startResources[Resources::RT_STONE];
            }
            if (wallMaterial == Resources::RT_STONE) {
                wallTiles = this->playerDataArray[playerID].currentResources[Resources::RT_STONE] * WLT_PER_RESOURCE;
                if (this->playerDataArray[playerID].partialStoneCounter != 0) {
                    --wallTiles;
                }
            } else if (wallMaterial == Resources::RT_WOOD) {
                wallTiles = this->playerDataArray[playerID].currentResources[Resources::RT_WOOD] * WLT_PER_RESOURCE;
                // this is the only leftover of the partial wood stuff from SH1
                if (this->playerDataArray[playerID].partialWoodCounter != 0) {
                    --wallTiles;
                }
            }
            if (wallTiles > WLT_MAX_PER_PLACEMENT) {
                return WLT_MAX_PER_PLACEMENT;
            }
        } else {
            wallTiles = WLT_FREE_BUILDING;
        }
        return wallTiles;
    }

}
}
