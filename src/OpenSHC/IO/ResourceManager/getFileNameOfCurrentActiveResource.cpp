#include "../ResourceManager.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C520
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C300
    char* ResourceManager::getFileNameOfCurrentActiveResource()
    {
        return this->resourceFileNameArray[this->currentActiveResourceType];
    }

} // namespace IO
} // namespace OpenSHC
