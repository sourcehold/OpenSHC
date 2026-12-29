// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471E30
    // FUNCTION: STRONGHOLDCRUSADER 0x00471C10
    void ResourceManager::mapNames_syncLoadedMapNames()
    {
        this->mapFileCounter = this->loadedMapsCount;
        for (int mapIndex = 0; mapIndex < (int)this->mapFileCounter; ++mapIndex) {
            _tcscpy(this->mapNames_getLoadedMapNameForIndex(mapIndex), this->mapNames[mapIndex]);
        }
    }

} // namespace IO
} // namespace OpenSHC
