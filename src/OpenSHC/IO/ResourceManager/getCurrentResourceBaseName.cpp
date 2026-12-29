#include "../ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentResourceCoreName.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046C5F0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046C5F0
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471F50
    // FUNCTION: STRONGHOLDCRUSADER 0x00471D30
    TCHAR* ResourceManager::getCurrentResourceBaseName()
    {
#ifdef UNICODE
        TCHAR const* _resourceName = this->getWideFileNameOfCurrentActiveResource();
        int basenameEnd = _tcslen(_resourceName);
        _tcscpy(DAT_CurrentResourceCoreName, TEXT(""));
#else
        char const* _resourceName = this->getFileNameOfCurrentActiveResource();
        int basenameEnd = strlen(_resourceName);
        DAT_CurrentResourceCoreName[0] = '\0';
#endif

        for (int basenameStart = basenameEnd - 1; basenameStart >= 0; --basenameStart) {
            if (_resourceName[basenameStart] == '.') {
                basenameEnd = basenameStart;
            }
            if (_resourceName[basenameStart] != '\\') {
                continue;
            }
            int basenameLength = 0;
            for (int i = basenameStart + 1; i < basenameEnd; ++i) {
#ifdef UNICODE
                // the language versions read the name from its start, by the length so far
                DAT_CurrentResourceCoreName[basenameLength] = _resourceName[basenameStart + 1 + basenameLength];
#else
                DAT_CurrentResourceCoreName[basenameLength] = _resourceName[i];
#endif
                ++basenameLength;
            }
            DAT_CurrentResourceCoreName[basenameLength] = '\0';
            break;
        }
        return DAT_CurrentResourceCoreName;
    }

} // namespace IO
} // namespace OpenSHC
