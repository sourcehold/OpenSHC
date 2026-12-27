#include "../EntityState.func.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401380
        // FUNCTION: STRONGHOLDCRUSADER 0x00401380
        void EntityState::setArrowTrailEntityParameters(
            int entityID, undefined4 entityType, int graphicType1, int graphicType2)
        {
            this->entityArray[entityID].entityType = (EntityTypeShort)entityType;
            this->entityArray[entityID].graphicType2 = graphicType2;
            this->entityArray[entityID].gmID = (short)graphicType1;
            this->entityArray[entityID].originX
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[(short)graphicType1].originX;
            this->entityArray[entityID].originY
                = (short)DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[(short)graphicType1].originY;
            this->entityArray[entityID].ticksPerAnimationFrame
                = (short)DAT_EntityDefinedData.ArrowTrailTicksPerAnimationFrame;
            this->entityArray[entityID].animationFrameCount
                = (short)DAT_EntityDefinedData.ArrowTrailAnimationFrameCount;
            if (graphicType1 == 135) {
                this->entityArray[entityID].ticksPerAnimationFrame = 1;
                this->entityArray[entityID].animationFrameCount = 3;
            }
        }

    }
}
}
