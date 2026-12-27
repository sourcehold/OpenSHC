#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471E00
    // FUNCTION: STRONGHOLDCRUSADER 0x00471BE0
    ResourceManager::ResourceManager()
    {
        this->mapFileCounter = 0;

        // FIXME?: Assuming the loadedMapNames is [500][1001], then this fill does not null the entire array.
        DAT_LowLevelMemory.fillMemory_ByteValue(500000, 0, this->loadedMapNames);
    }

} // namespace IO
} // namespace OpenSHC
