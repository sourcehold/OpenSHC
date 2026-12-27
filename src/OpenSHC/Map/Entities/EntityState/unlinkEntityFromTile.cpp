#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // removes the entity from the linked list of entities on its tile (at most 100 links are followed)
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401460
        // FUNCTION: STRONGHOLDCRUSADER 0x00401460
        void EntityState::unlinkEntityFromTile(uint entityID)
        {
            int tile = this->entityArray[entityID].tile;
            int count = 0;
            if (tile == 0) {
                return;
            }
            int prevID;
            // the popup entities below EC_POPUP_RESERVED have their own byte layer
            if (static_cast<int>(entityID) < Enums::EC_POPUP_RESERVED) {
                prevID = static_cast<unsigned char>(DAT_TileMapState.EntityLayerLT25[tile]);
                if (prevID == static_cast<int>(entityID)) {
                    DAT_TileMapState.EntityLayerLT25[tile]
                        = static_cast<char>(this->entityArray[entityID].nextEntityOnThisTileByID);
                    this->entityArray[entityID].nextEntityOnThisTileByID = 0;
                    return;
                }
                for (int currentID = prevID; currentID != 0;) {
                    ++count;
                    if (count >= 100) {
                        break;
                    }
                    prevID = currentID;
                    currentID = this->entityArray[currentID].nextEntityOnThisTileByID;
                    if (currentID == static_cast<int>(entityID)) {
                        break;
                    }
                    if (currentID == 0) {
                        return;
                    }
                }
                // the unlink written out in each arm (merged again after allocation): the extra zero store gives
                // the constant 0 enough benefit (3) to keep a register of its own, ebp, as in the original
                this->entityArray[prevID].nextEntityOnThisTileByID
                    = this->entityArray[entityID].nextEntityOnThisTileByID;
                this->entityArray[entityID].nextEntityOnThisTileByID = 0;
                return;
            } else {
                prevID = DAT_TileMapState.EntityLayer[tile];
                if (prevID == static_cast<int>(entityID)) {
                    DAT_TileMapState.EntityLayer[tile] = this->entityArray[entityID].nextEntityOnThisTileByID;
                    this->entityArray[entityID].nextEntityOnThisTileByID = 0;
                    return;
                }
                for (int currentID = prevID; currentID != 0;) {
                    ++count;
                    if (count >= 100) {
                        break;
                    }
                    prevID = currentID;
                    currentID = this->entityArray[currentID].nextEntityOnThisTileByID;
                    if (currentID == static_cast<int>(entityID)) {
                        break;
                    }
                    if (currentID == 0) {
                        return;
                    }
                }
                this->entityArray[prevID].nextEntityOnThisTileByID
                    = this->entityArray[entityID].nextEntityOnThisTileByID;
                this->entityArray[entityID].nextEntityOnThisTileByID = 0;
            }
        }

    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
