#include "../ResourceManager.func.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace IO {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00479730
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00479730
    void ResourceManager::resolveResourceFileName(FileResourceType resourceType, char const* shortFileName)
    {
        WCHAR wideFileName[1010]; // the size of the original's buffer
        DAT_WideCharMultiByteState.multiByteToWideCharacter(wideFileName, shortFileName);
        this->resolveResourceFileName(resourceType, wideFileName);
    }
#endif

}
}
