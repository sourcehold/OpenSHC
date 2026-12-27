#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401570
        // FUNCTION: STRONGHOLDCRUSADER 0x00401570
        BOOLEnum EntityState::updateAllFireEntitiesAtTile(int tile)
        {
            int iteration = 0;
            for (int entityID = DAT_TileMapState.EntityLayer[tile]; entityID != 0;
                entityID = this->entityArray[entityID].nextEntityOnThisTileByID) {
                if (++iteration >= 10) {
                    break;
                }
                if (this->entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FIRE) {
                    this->entityArray[entityID].firePhase_OR_flagState = 2;
                    this->entityArray[entityID].fireStrength = 1;
                    this->entityArray[entityID].animationFrame = 0;
                }
                if (entityID == this->entityArray[entityID].nextEntityOnThisTileByID) {
                    break;
                }
            }
            return FALSE;
        }

    }
}
}
