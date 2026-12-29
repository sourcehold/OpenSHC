// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/string-macros.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00478520
    // FUNCTION: STRONGHOLDCRUSADER 0x00478360
    void ResourceManager::resolveResourceFileName(FileResourceType resourceType, TCHAR const* shortFileName)
    {
        this->currentActiveResourceType = resourceType;
        switch (resourceType) {
        case FRT_GM:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_GM));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_SCENARIOS:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_SCENARIOS__005A64F4));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_GFX:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_GFX__005A5A1C));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_GFX8:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_GFX8__005A64EC));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_CASTLES:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_CASTLES__005A64E0));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_SAVES: {
            // NOTE: Requires direct, non-resolved call due to copy elision.
            TSTRING savePath(this->paths_getSavesPath(true));
            _tcscpy(this->resourceFileNameArray[resourceType], savePath.c_str());
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;
        }

        case FRT_HELP:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_HELP__005A5A24));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_BINKS:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_BINKS__005A64D8));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_FX:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_FX__005A5A2C));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_GFX_SPEECH: // FIXME: Wrong name? Should be FRT_FX_SPEECH, or not?
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_FX_SPEECH__005A64CC));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_MAPS: {
#ifdef OPENSHC_EXTREME
            // Crusader Extreme keeps its maps apart from the original's
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_MAPSEXTREME__005A64EC));
#else
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_MAPS__005A64C4));
#endif
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);

            if (this->doesFileExist(this->resourceFileNameArray[resourceType])) {
                return;
            }
            // NOTE: Requires direct, non-resolved calls due to copy elision.
            TSTRING documentMapsFolder(this->paths_getDocumentsMapsFolderString(true));
            _tcscpy(this->resourceFileNameArray[resourceType], documentMapsFolder.c_str());
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;
        }

        case FRT_SCORES:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(S_SCORES__005A64BC));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        case FRT_BMP:
            _tcscpy(this->resourceFileNameArray[resourceType], TEXT(""));
            _tcscat(this->resourceFileNameArray[resourceType], shortFileName);
            return;

        default:
            _tcscpy(this->resourceFileNameArray[resourceType], shortFileName);
            return;
        }
    }

} // namespace IO
} // namespace OpenSHC
