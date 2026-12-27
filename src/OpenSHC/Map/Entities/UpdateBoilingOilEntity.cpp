#include "../Entities.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00406FE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00406FD0
    void Entities::UpdateBoilingOilEntity()
    {
        short const travelledDistance = DAT_EntityState.entityArray[DAT_CurrentEntityID].travelledDistance;
        if (travelledDistance < 14) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 8;
        } else if (travelledDistance < 16) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 9;
        } else if (travelledDistance < 18) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 10;
        } else if (travelledDistance < 20) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 11;
        } else if (travelledDistance < 22) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 12;
        } else if (travelledDistance < 24) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 13;
        } else if (travelledDistance < 26) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 14;
        } else if (travelledDistance < 28) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 15;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 16;
        }
        if ((DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 3) == 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += 16;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            OpenSHC::Map::Entities::IgniteBoilingOilFire(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microX,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microY,
                DAT_TileMapState.HeightLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile] + 8, 5);
            DAT_SFXState.playSFXAtLocation(DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition, OpenSHC::DE::SHCDE::FX_FIRE_START);
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        }
    }

}
}
