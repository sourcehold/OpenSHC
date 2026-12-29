// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C540
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C320
    void ResourceManager::loadConfigPathTxt()
    {
        FILE* _File = OS::_fopen(s_configpath_txt_005a5a0c, s_rb_005a4e18);
        if (!_File) {
            return;
        }

        OS::_fseek(_File, 0, FILE_END);
        int _count = OS::_ftell(_File);
        OS::_fseek(_File, 0, FILE_BEGIN);

        if (_count > 500) {
            _count = 500;
        }

        char _configPathBufferUnk[1000];
        OS::_fread(_configPathBufferUnk, sizeof(char), _count, _File);

        _configPathBufferUnk[_count] = '\0';
        int index = 0;
        for (; index < _count; ++index) {
            if (_configPathBufferUnk[index] == '\r' || _configPathBufferUnk[index] == '\n') {
                _configPathBufferUnk[index] = '\0';
                break;
            }
        }
        if (index > 2) {
            if (_configPathBufferUnk[index - 1] == '\\') {
                _configPathBufferUnk[index - 1] = '\0';
            }
            this->isConfigPathLoaded = true;
#ifdef UNICODE
            DAT_WideCharMultiByteState.multiByteToWideCharacter(this->configPath, _configPathBufferUnk);
#else
            strcpy(this->configPath, _configPathBufferUnk);
#endif
        }

        OS::_fclose(_File);
    }

} // namespace IO
} // namespace OpenSHC
