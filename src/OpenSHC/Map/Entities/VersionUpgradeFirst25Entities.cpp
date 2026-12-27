#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Entities/Entity.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00408260
    // FUNCTION: STRONGHOLDCRUSADER 0x00408250
    void Entities::VersionUpgradeFirst25Entities()
    {
        for (DAT_CurrentEntityID = 1; (int)DAT_CurrentEntityID < 25; ++DAT_CurrentEntityID) {
            int entityID = DAT_CurrentEntityID;
            if (DAT_EntityState.entityArray[entityID].logicalState == 2) {
                DAT_EntityState.removeEntityFromTileLinkedList(entityID);
                DAT_EntityState.processEntityHitBuildingOrUnit(entityID);
            }
        }
    }

}
}
