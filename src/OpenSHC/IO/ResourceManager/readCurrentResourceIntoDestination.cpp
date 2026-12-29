#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472070
    // FUNCTION: STRONGHOLDCRUSADER 0x00471E50
    BOOLEnum ResourceManager::readCurrentResourceIntoDestination(void* destination, size_t size)
    {
#ifdef UNICODE
        this->fileHandle = OS::_ucrt_open(this->getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _Filename = this->getFileNameOfCurrentActiveResource();
        this->fileHandle = OS::_ucrt_open(_Filename, _O_BINARY, 0);
#endif
        if (this->fileHandle == -1) {
            return FALSE;
        }
        this->loadPositionInCurrentResource = OS::_ucrt_read(this->fileHandle, destination, size);
        OpenSHC::OS::_ucrt_close(this->fileHandle);
        return TRUE;
    }

} // namespace IO
} // namespace OpenSHC
