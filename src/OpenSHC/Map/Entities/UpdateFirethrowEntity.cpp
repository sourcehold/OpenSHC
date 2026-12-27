#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00405B80
    // FUNCTION: STRONGHOLDCRUSADER 0x00405B70
    void Entities::UpdateFirethrowEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter != 0) {
            Entities::AFireSpreadFunction(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microX,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].microY,
                DAT_TileMapState.HeightLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile], 2, 1);
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = 7;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = 7;
        }
    }

}
}
