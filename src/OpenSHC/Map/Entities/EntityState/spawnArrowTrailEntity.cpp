#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004083B0
        // FUNCTION: STRONGHOLDCRUSADER 0x004083A0
        int EntityState::spawnArrowTrailEntity(
            int microX, int microY, int height, EntityType entityType, int graphicType1, int graphicType2)
        {
            int entityID = this->everyTenTicks;
            for (; entityID < countof(this->entityArray); entityID++) {
                if (this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_UNUSED) {
                    break;
                }
                if (entityID >= countof(this->entityArray) - 1) {
                    return 0;
                }
            }
            if (entityID >= this->maxEntityCount) {
                this->maxEntityCount = entityID + 1;
            }
            this->everyTenTicks = entityID;
            this->entityArray[entityID].uid = DAT_GameCore.uniqueGameObjectTracker;
            DAT_GameCore.uniqueGameObjectTracker++;
            this->entityArray[entityID].spawnTick = DAT_GameCore.mapTimeInTicks;
            this->entityArray[entityID].microX = microX;
            this->entityArray[entityID].microY = microY;
            this->entityArray[entityID].height = height;
            this->entityArray[entityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_SPAWNED_NO_MOVE;
            this->entityArray[entityID].renderColorPlayerID = 0;
            this->setArrowTrailEntityParameters(entityID, entityType, graphicType1, graphicType2);
            this->entityArray[entityID].animationTickCounter = 0;
            this->entityArray[entityID].animationFrame = 0;
            this->entityArray[entityID].blendStrength = 0;
            this->processEntityHitBuildingOrUnit(entityID);
            this->calculateEntityDrawOffset(entityID);
            uint const savedCurrentEntityID = DAT_CurrentEntityID;
            DAT_CurrentEntityID = entityID;
            DAT_EntityDefinedData.EntityCallbacks[this->entityArray[entityID].entityType]();
            DAT_CurrentEntityID = savedCurrentEntityID;
            return entityID;
        }

    }
}
}
