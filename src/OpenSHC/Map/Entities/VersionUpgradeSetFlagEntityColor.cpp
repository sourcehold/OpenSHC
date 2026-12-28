#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Entity.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004038C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004038B0
    void Entities::VersionUpgradeSetFlagEntityColor()
    {
        for (DAT_CurrentEntityID = 1; (int)DAT_CurrentEntityID < OPENSHC_MAX_ENTITIES; ++DAT_CurrentEntityID) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState == 2
                && (DAT_EntityState.entityArray[DAT_CurrentEntityID].entityType == Entities::ET_FLAG_1
                    || DAT_EntityState.entityArray[DAT_CurrentEntityID].entityType == Entities::ET_FLAG_4
                    || DAT_EntityState.entityArray[DAT_CurrentEntityID].entityType == Entities::ET_FLAG_2
                    || DAT_EntityState.entityArray[DAT_CurrentEntityID].entityType == Entities::ET_FLAG_3)) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].renderColorPlayerID
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].owner;
            }
        }
    }

}
}
