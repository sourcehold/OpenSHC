#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00401570
        BOOLEnum EntityState::updateAllFireEntitiesAtTile(int tile)
        {
            int iteration = 0;
            for (int entityID = DAT_TileMapState::instance.EntityLayer[tile]; entityID != 0;
                entityID = this->entityArray[entityID].nextEntityOnThisTileByID) {
                if (++iteration >= 10) {
                    break;
                }
                if (this->entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FIRE) {
                    this->entityArray[entityID].someTracker = 2;
                    this->entityArray[entityID].fireParameter_0xb6 = 1;
                    this->entityArray[entityID].unknownAnimationFrameRelated = 0;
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
