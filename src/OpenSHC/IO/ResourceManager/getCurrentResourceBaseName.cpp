#include "../ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentResourceCoreName.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471F50
    // FUNCTION: STRONGHOLDCRUSADER 0x00471D30
    char* ResourceManager::getCurrentResourceBaseName()
    {
        char const* _resourceName = this->getFileNameOfCurrentActiveResource();
        int basenameEnd = strlen(_resourceName);
        DAT_CurrentResourceCoreName[0] = '\0';

        for (int basenameStart = basenameEnd - 1; basenameStart >= 0; --basenameStart) {
            if (_resourceName[basenameStart] == '.') {
                basenameEnd = basenameStart;
            }
            if (_resourceName[basenameStart] != '\\') {
                continue;
            }
            int basenameLength = 0;
            for (int i = basenameStart + 1; i < basenameEnd; ++i) {
                DAT_CurrentResourceCoreName[basenameLength] = _resourceName[i];
                ++basenameLength;
            }
            DAT_CurrentResourceCoreName[basenameLength] = '\0';
            break;
        }
        return DAT_CurrentResourceCoreName;
    }

} // namespace IO
} // namespace OpenSHC
