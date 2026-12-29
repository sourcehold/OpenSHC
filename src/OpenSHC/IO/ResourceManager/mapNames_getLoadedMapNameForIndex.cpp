#include "../ResourceManager.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C500
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C2E0
    TCHAR* ResourceManager::mapNames_getLoadedMapNameForIndex(int mapIndex)
    {
        if (mapIndex >= 500) {
            return NULL;
        }
        return this->loadedMapNames[mapIndex];
    }

} // namespace IO
} // namespace OpenSHC
