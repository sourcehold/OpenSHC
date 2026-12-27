#include "../ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C420
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C200
    void ResourceManager::loadMapMetaByID(dword id)
    {
        DAT_GameCore.mapType = this->mapMetaInfoArray[id].mapType;
        DAT_GameCore.savedMapLocked = this->mapMetaInfoArray[id].mapLocked;
        DAT_GameCore.savedMapBalance = this->mapMetaInfoArray[id].mapBalance;
        DAT_GameCore.savedMapEndInt2 = this->mapMetaInfoArray[id].mapEndInt2;
        DAT_GameCore.mapPlayerCount = this->mapMetaInfoArray[id].mapPlayerCount;
        DAT_MapPropertiesState.scenarionMissionType = this->mapMetaInfoArray[id].int0;
        DAT_MapPropertiesState.scenarioMissionSiegeOrInvasion = this->mapMetaInfoArray[id].mapType2;
        DAT_GameCore.mapU4Int0_2 = 0;
    }

} // namespace IO
} // namespace OpenSHC
