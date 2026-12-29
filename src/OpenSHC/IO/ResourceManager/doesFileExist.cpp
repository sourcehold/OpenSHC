#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C640
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C420
    BOOLEnum ResourceManager::doesFileExist(TCHAR* filename)
    {
#ifdef UNICODE
        int _fileHandle = OS::_ucrt_wopen(filename, _O_BINARY, 0);
#else
        int _fileHandle = OS::_ucrt_open(filename, _O_BINARY, 0);
#endif
        if (_fileHandle == -1) {
            return FALSE;
        }
        OS::_ucrt_close(_fileHandle);
        return TRUE;
    }

} // namespace IO
} // namespace OpenSHC
