#pragma warning(disable : 4996)

#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "string.h"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E660
    // FUNCTION: STRONGHOLDCRUSADER 0x0047E490
    void GameSynchronyState::readGameSpyConfig()
    {
        HKEY__* _key;
        DWORD _valueType;
        DWORD _valueSize = 512;
        this->gameSpyArcadeAvailable = 0;
        LONG _result = RegOpenKeyExA(HKEY_CURRENT_USER, S_SOFTWARE_GAMESPY_GAMESPY_ARCADE_005A6F6C, 0, KEY_READ, &_key);
        if (!_result) {
            _result = RegQueryValueExA(
                _key, S_INSTDIR_005A6F64, (DWORD*)0x0, &_valueType, (BYTE*)this->shellExecuteTarget, &_valueSize);
            RegCloseKey(_key);
            if (!_result) {
                // The original indexes with the full length, so this reads the terminator and the
                // branch is always taken; a trailing-separator test would have wanted length - 1.
                if (this->shellExecuteTarget[strlen(this->shellExecuteTarget)] != '\\') {
                    strcat(this->shellExecuteTarget, S___005A6F60);
                }
                strcat(this->shellExecuteTarget, S_APHEX_EXE_005A6F54);
                FILE* _file = OS::_fopen(this->shellExecuteTarget, S_RB_005A4E18);
                if (_file != (FILE*)0) {
                    this->gameSpyArcadeAvailable = 1;
                    OS::_fclose(_file);
                }
            }
        }
    }

}
}
