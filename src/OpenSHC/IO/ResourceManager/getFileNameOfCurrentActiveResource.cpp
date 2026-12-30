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

    // GLOBAL: STRONGHOLDCRUSADER_JAPANESE 0x00DF5718
    // GLOBAL: STRONGHOLDCRUSADER_CHINESE 0x00DF5718
    // the multibyte copy that getFileNameOfCurrentActiveResource returns (a global of its own, not a function's
    // static, so that the layout's data-order.txt places it among the globals, where the original has it)
    __declspec(selectany) char DAT_MultiByteFileNameOfCurrentActiveResource[1000];

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046C5C0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046C5C0
    char* ResourceManager::getFileNameOfCurrentActiveResource()
    {
        DAT_WideCharMultiByteState.wideCharToMultiByteComplete(DAT_MultiByteFileNameOfCurrentActiveResource,
            this->resourceFileNameArray[this->currentActiveResourceType]);
        return DAT_MultiByteFileNameOfCurrentActiveResource;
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
