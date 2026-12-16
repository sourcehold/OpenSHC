#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004023F0
    void Entities::UpdateSeagullEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].targetZ == 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection + 145;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection + 161;
            return;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 < 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 3;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 8) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 1
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection * 8;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection + 129;
        short const randomValue = SEC_RNG.currentNumber2;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 > 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2--;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 == 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 = -10 - randomValue % 50;
            }
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 < 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2++;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 == 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 = randomValue % 200 + 170;
            }
        }
    }

}
}
