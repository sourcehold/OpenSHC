#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Entities::EntityType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FC810
    // FUNCTION: STRONGHOLDCRUSADER 0x004FC490
    void TileMapState::generateDustClouds()
    {
        int const seed = SEC_RNG.currentNumber2;
        SEC_RNG.nextRandomNumber2();
        this->SEC_Section1052 += 1;
        if (seed % 500 == this->SEC_Section1052 % 500) {
            this->SEC_Section1053 = seed % 180;
        }
        if (seed % 1200 == this->SEC_Section1052 % 1200) {
            this->SEC_Section1054 = seed % 180;
        }
        if (this->SEC_Section1053 != 0) {
            this->SEC_Section1053 -= 1;
        }
        if (this->SEC_Section1054 != 0) {
            this->SEC_Section1054 -= 1;
        }

        for (int i = 0; i < this->temporaryTerrainTypeIndex; i++) {
            if ((this->RandomLayer[this->temporaryTerrainTypeArray[i]] ^ seed) % 64 != this->SEC_Section1052 % 64) {
                continue;
            }
            int const tileY
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[this->temporaryTerrainTypeArray[i]];
            int const tileX
                = this->temporaryTerrainTypeArray[i] - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
            int const variant = this->temporaryTerrainTypeBinaryArray[i];
            if (variant == 0) {
                if (this->SEC_Section1054 == 0) {
                    DAT_EntityState.spawnProjectileEntity(0, 0, 0, tileX * 8 + 4, tileY * 8 + 4,
                        this->HeightLayer[this->temporaryTerrainTypeArray[i]], 0, 0, 0,
                        OpenSHC::Map::Entities::ET_DUST_CLOUD, variant);
                }
            } else if (this->SEC_Section1053 == 0) {
                if (variant == 1) {
                    DAT_EntityState.spawnProjectileEntity(0, 0, 0, tileX * 8 + 4, tileY * 8 + 4,
                        this->HeightLayer[this->temporaryTerrainTypeArray[i]], 0, 0, 0,
                        OpenSHC::Map::Entities::ET_DUST_CLOUD, variant);
                } else {
                    DAT_EntityState.spawnProjectileEntity(0, 0, 0, tileX * 8 + 4, tileY * 8 + 4,
                        this->HeightLayer[this->temporaryTerrainTypeArray[i]], 0, 0, 0,
                        OpenSHC::Map::Entities::ET_DUST_CLOUD, 2);
                }
            }
        }
    }

}
}
