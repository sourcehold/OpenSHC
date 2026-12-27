#include "../BuildingsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410810
        // FUNCTION: STRONGHOLDCRUSADER 0x00410800
        void BuildingsState::spawnRandomFireEffectOnBuilding(int buildingID, undefined4 playerID)
        {
            if (this->buildings[buildingID].fireDuration < 400) {
                return;
            }
            int const size = this->buildings[buildingID].widthOrHeight;
            if (size <= 3) {
                if ((this->buildings[buildingID].randomSeed + this->buildings[buildingID].fireDuration)
                        % (24 - size * 5)
                    != 0) {
                    return;
                }
            } else if (size <= 6) {
                if ((this->buildings[buildingID].randomSeed + this->buildings[buildingID].fireDuration)
                        % ((8 - size) * 5)
                    != 0) {
                    return;
                }
            } else {
                if ((this->buildings[buildingID].randomSeed + this->buildings[buildingID].fireDuration)
                        % ((16 - size) * 5)
                    != 0) {
                    return;
                }
            }
            int const height = DAT_TileMapState.HeightLayer[this->buildings[buildingID].currentTilePositionAdjusted];
            int const x = (SEC_RNG.currentNumber2 % (int)this->buildings[buildingID].widthOrHeight
                              + this->buildings[buildingID].x)
                * 8;
            int const y = ((SEC_RNG.currentNumber2 >> 8) % (int)this->buildings[buildingID].widthOrHeight
                              + this->buildings[buildingID].y)
                * 8;
            // EntityType has no constant for 32.
            DAT_EntityState.spawnProjectileEntity(
                5, playerID, 0, x, y, height, x, y, height, (Entities::EntityType)32, 0);
            SEC_RNG.nextRandomNumber1();
            if ((SEC_RNG.currentNumber1 & 1) != 0) {
                DAT_SFXState.playSFXAtLocation(x / 8, y / 8, DE::SHCDE::FX_FIRE_POP);
            }
        }

    }
}
}
