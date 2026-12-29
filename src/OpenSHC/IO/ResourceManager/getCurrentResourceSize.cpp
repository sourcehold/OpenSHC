#include "../ResourceManager.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004720D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471EB0
    int ResourceManager::getCurrentResourceSize()
    {
#ifdef UNICODE
        this->fileHandle = OS::_ucrt_open(this->getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _filename = this->getFileNameOfCurrentActiveResource();
        this->fileHandle = OS::_ucrt_open(_filename, _O_BINARY, 0);
#endif
        if (this->fileHandle == -1) {
            return 0;
        }
        OS::_ucrt_lseek(this->fileHandle, 0, FILE_END);
        int _fileSize = OS::_ucrt_tell(this->fileHandle);
        OS::_ucrt_close(this->fileHandle);
        return _fileSize;
    }

} // namespace IO
} // namespace OpenSHC
