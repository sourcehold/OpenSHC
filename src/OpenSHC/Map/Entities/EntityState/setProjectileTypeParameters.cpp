#include "../EntityState.func.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004011D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004011D0
        void EntityState::setProjectileTypeParameters(int entityID, EntityType entityType)
        {
            this->entityArray[entityID].entityType = (EntityTypeShort)entityType;
            this->entityArray[entityID].gmID = (short)DAT_EntityDefinedData.ProjectileGmIDs[entityType];
            this->entityArray[entityID].graphicType2Base
                = (short)DAT_EntityDefinedData.ProjectileGraphicOffsets[entityType];
            this->entityArray[entityID].originX
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->entityArray[entityID].gmID]
                      .originX;
            this->entityArray[entityID].originY
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->entityArray[entityID].gmID]
                      .originY;
            this->entityArray[entityID].ticksPerAnimationFrame
                = (short)DAT_EntityDefinedData.ProjectileTicksPerAnimationFrame[entityType];
            int const curveType = DAT_EntityDefinedData.EntityArrayCurveTypeForProjectileType[entityType];
            if (curveType != 0 && curveType != 6 && curveType != 9) {
                this->entityArray[entityID].startingAngle
                    = (short)DAT_EntityDefinedData.EntityArrayProjectileVelocityForProjectileType[entityType];
            } else {
                this->entityArray[entityID].launchVelocity
                    = (short)DAT_EntityDefinedData.EntityArrayProjectileVelocityForProjectileType[entityType];
            }
            this->entityArray[entityID].flightTimeStep
                = DAT_EntityDefinedData.ProjectileGravityPerEntityType[entityType];
            this->entityArray[entityID].field_0x5a = (short)DAT_EntityDefinedData.field_0x2ac[entityType - 10];
            this->entityArray[entityID].gmLookupValue
                = (short)DAT_EntityDefinedData.ProjectileTrailEffectTypes[entityType - 10];
            switch (entityType) {
            case 11:
                this->entityArray[entityID].originX += -1;
                this->entityArray[entityID].originY += -2;
                break;
            case 12:
                this->entityArray[entityID].originX += 8;
                this->entityArray[entityID].originY += -8;
                break;
            case 13:
                this->entityArray[entityID].originX += 8;
                this->entityArray[entityID].originY += -7;
                break;
            case 10:
            case 14:
            case 15:
                this->entityArray[entityID].originX += -1;
                this->entityArray[entityID].originY += -7;
                break;
            }
        }

    }
}
}
