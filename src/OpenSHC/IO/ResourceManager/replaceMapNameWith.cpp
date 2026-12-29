#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471EF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471CD0
    void ResourceManager::replaceMapNameWith(dword id1, dword id2)
    {
        if (id1 == id2) {
            return;
        }
        DAT_LowLevelMemory.copyData(1000 * sizeof(TCHAR), this->loadedMapNames[id1], this->loadedMapNames[id2]);
        this->mapFileTimes[id2] = this->mapFileTimes[id1];
    }

} // namespace IO
} // namespace OpenSHC
