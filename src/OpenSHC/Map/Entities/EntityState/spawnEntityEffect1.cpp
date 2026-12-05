#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x004083A0
        int EntityState::spawnEntityEffect1(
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
            this->entityArray[entityID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
            DAT_GameCore::instance.uniqueGameObjectTracker++;
            this->entityArray[entityID].field_0x34 = DAT_GameCore::instance.mapTimeInTicks;
            this->entityArray[entityID].microX = microX;
            this->entityArray[entityID].microY = microY;
            this->entityArray[entityID].height = height;
            this->entityArray[entityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_SPAWNED_NO_MOVE;
            this->entityArray[entityID].colorUnk = 0;
            MACRO_CALL_MEMBER(EntityState_Func::drawEntityEffect, this)(
                entityID, entityType, graphicType1, graphicType2);
            this->entityArray[entityID].field_0x12 = 0;
            this->entityArray[entityID].unknownAnimationFrameRelated = 0;
            this->entityArray[entityID].blendStrength = 0;
            MACRO_CALL_MEMBER(EntityState_Func::processEntityHitBuildingOrUnit, this)(entityID);
            MACRO_CALL_MEMBER(EntityState_Func::calculateEntityDrawOffset, this)(entityID);
            uint const savedCurrentEntityID = DAT_CurrentEntityID::instance;
            DAT_CurrentEntityID::instance = entityID;
            DAT_EntityDefinedData::instance.EntityCallbacks[this->entityArray[entityID].entityType]();
            DAT_CurrentEntityID::instance = savedCurrentEntityID;
            return entityID;
        }

    }
}
}
