#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471E70
    // FUNCTION: STRONGHOLDCRUSADER 0x00471C50
    void ResourceManager::swapMapDataWithNextMap(int _mapFileIndex)
    {
        DAT_LowLevelMemory.copyData(
            1000 * sizeof(TCHAR), this->loadedMapNames[_mapFileIndex], this->resourceFileNameArray);
        DAT_LowLevelMemory.copyData(
            1000 * sizeof(TCHAR), this->loadedMapNames[_mapFileIndex + 1], this->loadedMapNames[_mapFileIndex]);
        DAT_LowLevelMemory.copyData(
            1000 * sizeof(TCHAR), this->resourceFileNameArray, this->loadedMapNames[_mapFileIndex + 1]);

        dword const nextFileTime = this->mapFileTimes[_mapFileIndex];
        this->mapFileTimes[_mapFileIndex] = this->mapFileTimes[_mapFileIndex + 1];
        this->mapFileTimes[_mapFileIndex + 1] = nextFileTime;
    }

} // namespace IO
} // namespace OpenSHC
