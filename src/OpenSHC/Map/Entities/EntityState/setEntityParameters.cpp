#include "../EntityState.func.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004012F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004012F0
        void EntityState::setEntityParameters(int entityID, undefined4 entityType, int gmLookupValue)
        {
            this->entityArray[entityID].entityType = (EntityTypeShort)entityType;
            this->entityArray[entityID].gmLookupValue = (short)gmLookupValue;
            this->entityArray[entityID].gmID = (short)DAT_EntityDefinedData.EntityGmIDs[gmLookupValue];
            this->entityArray[entityID].graphicType2Base
                = (short)DAT_EntityDefinedData.EntityGraphicOffsets[gmLookupValue];
            this->entityArray[entityID].originX
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->entityArray[entityID].gmID]
                      .originX;
            this->entityArray[entityID].originY
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->entityArray[entityID].gmID]
                      .originY;
            this->entityArray[entityID].ticksPerAnimationFrame
                = (short)DAT_EntityDefinedData.EffectTicksPerAnimationFrame[gmLookupValue];
            this->entityArray[entityID].animationFrameCount
                = (short)DAT_EntityDefinedData.EffectAnimationFrameCounts[gmLookupValue];
            if (gmLookupValue == 1) {
                this->entityArray[entityID].animationFrameCount = 5;
                this->entityArray[entityID].ticksPerAnimationFrame = 3;
                this->entityArray[entityID].blendStrength = 16;
            }
        }

    }
}
}
