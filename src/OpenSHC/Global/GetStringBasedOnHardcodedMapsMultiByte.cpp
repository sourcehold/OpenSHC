#include "../Global.func.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Global {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004733F0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004733F0
    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(char* mapName, int* hardcodedMapDescriptionGroupNum)
    {
        // for a name that is not one of the game's maps, the original returns its own copy here: it is gone when
        // the caller reads it
        WCHAR wideMapName[1000];
        DAT_WideCharMultiByteState.multiByteToWideCharacter(wideMapName, mapName);
        return GetStringBasedOnHardcodedMaps(wideMapName, hardcodedMapDescriptionGroupNum);
    }
#endif

}
}
