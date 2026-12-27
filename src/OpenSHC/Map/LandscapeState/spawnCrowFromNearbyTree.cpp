#include "../LandscapeState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using DE::SHCDE::eSFX;
    using Game::Player::PlayerData;
    using Map::Entities::EntityType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F34E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3150
    void LandscapeState::spawnCrowFromNearbyTree(int unitID)
    {
        BOOL playedSound = FALSE;
        for (int direction = 0; direction < 8; direction++) {
            int const y = DAT_UnitsState.units[unitID].y;
            int const tile
                = DAT_TileMapState.directionTranslationMatrix[y][direction] + DAT_UnitsState.units[unitID].tile;
            // The original reads the tile's organism once (0x004F319F) and widens that value for the tree id
            // (0x004F31B0)
            if (DAT_TileMapState.OrganismLayer[tile] == 0) {
                continue;
            }
            int const treeID = DAT_TileMapState.OrganismLayer[tile];
            if (treeID >= this->maxTreeCount) {
                continue;
            }
            if (this->trees[treeID].state != 2 || this->trees[treeID].hasCrow == 0
                || this->trees[treeID].crowCooldown != 0) {
                continue;
            }
            int const playerID = DAT_UnitsState.units[unitID].owner;
            int targetX = 0;
            int targetY = 0;
            int closestDistance = 10000;
            for (int keepPlayerID = 1; keepPlayerID < 9; keepPlayerID++) {
                if (keepPlayerID == playerID
                    || !DAT_GameState.playerDataArray[keepPlayerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                        .id) {
                    continue;
                }
                int const distanceX = abs(DAT_UnitsState.units[unitID].x
                    - DAT_GameState.playerDataArray[keepPlayerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                        .xEntry);
                int const distanceY = abs(y
                    - DAT_GameState.playerDataArray[keepPlayerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                        .yEntry);
                int const distance = distanceX > distanceY ? distanceX : distanceY;
                if (distance < closestDistance) {
                    targetX = SEC_RNG.currentNumber2 % 5 - 2
                        + DAT_GameState.playerDataArray[keepPlayerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                              .xEntry;
                    targetY = (SEC_RNG.currentNumber2 >> 8) % 5 - 2
                        + DAT_GameState.playerDataArray[keepPlayerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                              .yEntry;
                    closestDistance = distance;
                }
            }
            if (closestDistance == 10000) {
                targetX = DAT_UnitsState.units[unitID].x - 50 + SEC_RNG.currentNumber2 % 100;
                targetY = (SEC_RNG.currentNumber2 >> 8) % 100 - 50 + y;
                SEC_RNG.nextRandomNumber2();
            }
            DAT_EntityState.spawnProjectileEntity(unitID, DAT_UnitsState.units[unitID].owner, 0,
                this->trees[treeID].xPosition * 8, this->trees[treeID].yPosition * 8,
                DAT_TileMapState.HeightLayer[this->trees[treeID].tile] + 30, targetX * 8, targetY * 8, 250,
                Map::Entities::ET_CROW, 0);
            this->trees[treeID].crowCooldown = SEC_RNG.currentNumber2 % CRWT_COOLDOWN_RANDOM + CRWT_COOLDOWN_MIN;
            if (!playedSound) {
                DAT_SFXState.playSFXAtLocation(
                    this->trees[treeID].xPosition, this->trees[treeID].yPosition, DE::SHCDE::FX_CROW);
                playedSound = TRUE;
            }
        }
    }

}
}
