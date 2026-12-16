// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046C2E0
    char* ResourceManager::mapNames_getLoadedMapNameForIndex(int mapIndex)
    {
        if (mapIndex >= 500) {
            return NULL;
        }
        return this->loadedMapNames[mapIndex];
    }

    // FUNCTION: STRONGHOLDCRUSADER 0x00471C10
    void ResourceManager::mapNames_syncLoadedMapNames()
    {
        this->mapFileCounter = this->loadedMapsCount;
        for (int mapIndex = 0; mapIndex < (int)this->mapFileCounter; ++mapIndex) {
            strcpy(this->mapNames_getLoadedMapNameForIndex(mapIndex), this->mapNames[mapIndex]);
        }
    }

    // FUNCTION: STRONGHOLDCRUSADER 0x00478C60
    void ResourceManager::mapNames_filterMapsIfMapLock()
    {
        int const currentFileNumber = DAT_ResourceManager.mapFileCounter;

        int id2 = 0;
        for (int id1 = 0; id1 < currentFileNumber; ++id1) {
            char* mapName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(id1);

            char mapFileName[1008];
            strcpy(mapFileName, mapName);
            strcat(mapFileName, s__map_005a2294);
            this->resolveResourceFileName(FRT_MAPS, mapFileName);
            FilePackagerObj.readMapHeader(FALSE);
            if (DAT_GameCore.savedMapLocked == Map::MLS_EDITABLE) {
                this->replaceMapNameWith(id1, id2);
                ++id2;
            } else {
                --DAT_ResourceManager.mapFileCounter;
            }
        }
    }

} // namespace IO
} // namespace OpenSHC
