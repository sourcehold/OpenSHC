#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00405C10
    // FUNCTION: STRONGHOLDCRUSADER 0x00405C00
    void Entities::UpdateHeadsOnSpikesEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 + 1;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2--;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 == 0) {
            short const randomValue = SEC_RNG.currentNumber2;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 = randomValue % 500 + 300;
            int const targetTileX = DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition + randomValue % 100 - 50;
            int const targetTileY
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition + (randomValue >> 8) % 100 - 50;
            SEC_RNG.nextRandomNumber2();
            DAT_EntityState.spawnProjectileEntity(0, DAT_EntityState.entityArray[DAT_CurrentEntityID].owner, 0,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microX,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microY,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].height + 50, targetTileX * 8, targetTileY * 8, 250,
                OpenSHC::Map::Entities::ET_CROW, 0);
        }
    }

}
}
