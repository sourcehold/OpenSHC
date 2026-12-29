#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046C8C0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046C8C0
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004723A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00472180
    int ResourceManager::fileHashFunctionByteByByte()
    {
        int _total = 0;

#ifdef UNICODE
        // the language versions open the wide name
        int _fileHandle = OS::_ucrt_wopen(this->getWideFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _fileName = this->getFileNameOfCurrentActiveResource();
        int _fileHandle = OS::_ucrt_open(_fileName, _O_BINARY, 0);
#endif
        if (_fileHandle == -1) {
            return -1;
        }

        char _first1024chars[1024];
        int _numReadUnk;
        do {
            _numReadUnk = OS::_ucrt_read(_fileHandle, _first1024chars, sizeof(_first1024chars));

            for (int i = 0; i < _numReadUnk; ++i) {
                _total += _first1024chars[i];
            }
        } while (_numReadUnk != 0);
        OS::_ucrt_close(_fileHandle);
        return _total;
    }

} // namespace IO
} // namespace OpenSHC
