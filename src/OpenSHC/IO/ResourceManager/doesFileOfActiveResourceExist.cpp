#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471FE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471DC0
    BOOLEnum ResourceManager::doesFileOfActiveResourceExist()
    {
#ifdef UNICODE
        int fileDescriptor = OpenSHC::OS::_ucrt_open(this->getFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _Filename = this->getFileNameOfCurrentActiveResource();
        int fileDescriptor = OpenSHC::OS::_ucrt_open(_Filename, _O_BINARY, 0);
#endif
        if (fileDescriptor == -1) {
            return FALSE;
        }
        OpenSHC::OS::_ucrt_close(fileDescriptor);
        return TRUE;
    }

} // namespace IO
} // namespace OpenSHC
