#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402A20
    void Entities::UpdateFlag3Entity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
        if ((DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition & 0x1f) >= DAT_LandscapeState.wind.countdown) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 = DAT_LandscapeState.wind.value;
        }
        switch (DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker) {
        case 0: {
            int const frameOffset
                = DAT_EntityDefinedData.Flag3AnimationFrames1[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frameOffset <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2;
                return;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frameOffset - 1;
            return;
        }
        case 1:
        case 2: {
            int const frameOffset
                = DAT_EntityDefinedData.Flag3AnimationFrames2[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frameOffset <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2;
                return;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frameOffset - 1;
            return;
        }
        }
    }

}
}
