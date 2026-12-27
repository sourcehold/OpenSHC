#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C1E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BE60
        void TroopValueState::registerSpottedEnemyTile(int enemyTile)
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                || 0 < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                        .id) {
                return;
            }
            int const unitID = DAT_TileMapState.UnitLayer[enemyTile];
            if (unitID <= 0 || DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[unitID].owner] == -1
                || DAT_UnitsState.units[unitID].isSelectable_OR_matchTime == 0) {
                return;
            }
            int const entityID = DAT_TileMapState.EntityLayer[enemyTile];
            if (entityID && DAT_EntityState.entityArray[entityID].entityType == Map::Entities::ET_FIRE) {
                return;
            }
            int freeSlot = -1;
            for (int slot = 0; slot < countof(DAT_TroopValueState.attackInfo.spottedEnemyTiles); ++slot) {
                int const tile = DAT_TroopValueState.attackInfo.spottedEnemyTiles[slot].tile;
                if (tile == enemyTile) {
                    return;
                }
                if (!tile && freeSlot == -1) {
                    freeSlot = slot;
                }
            }
            if (-1 < freeSlot) {
                DAT_TroopValueState.attackInfo.spottedEnemyTiles[freeSlot].tile = enemyTile;
                DAT_TroopValueState.attackInfo.spottedEnemyTiles[freeSlot].value = SETL_COUNTDOWN;
            }
        }

    }
}
}
