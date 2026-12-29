#include "../ResourceManager.func.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace IO {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046C5A0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046C5A0
    TCHAR* ResourceManager::getWideFileNameOfCurrentActiveResource()
    {
        return this->resourceFileNameArray[this->currentActiveResourceType];
    }

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046C5C0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046C5C0
    char* ResourceManager::getFileNameOfCurrentActiveResource()
    {
        static char multiByteFileName[1000];
        DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
            multiByteFileName, this->resourceFileNameArray[this->currentActiveResourceType]);
        return multiByteFileName;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C520
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C300
    char* ResourceManager::getFileNameOfCurrentActiveResource()
    {
        return this->resourceFileNameArray[this->currentActiveResourceType];
    }
#endif

} // namespace IO
} // namespace OpenSHC
