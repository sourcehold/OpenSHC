// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00478E30
    // FUNCTION: STRONGHOLDCRUSADER 0x00478C60
    void ResourceManager::mapNames_filterMapsIfMapLock()
    {
        int const currentFileNumber = DAT_ResourceManager.mapFileCounter;

        int id2 = 0;
        for (int id1 = 0; id1 < currentFileNumber; ++id1) {
            TCHAR* mapName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(id1);

            TCHAR mapFileName[OPENSHC_FILE_NAME_BUFFER_LENGTH];
            _tcscpy(mapFileName, mapName);
#ifdef UNICODE
            _tcscat(mapFileName, TEXT(S__MAP_005A2294));
#else
            strcat(mapFileName, s__map_005a2294);
#endif
            this->resolveResourceFileName(FRT_MAPS, mapFileName);
            FilePackagerObj.readMapHeader(FALSE);
            if (DAT_GameCore.savedMapLocked == Map::MLS_EDITABLE) {
                this->replaceMapNameWith(id1, id2);
                ++id2;
            } else {
                --DAT_ResourceManager.mapFileCounter;
            }
        }
    }

} // namespace IO
} // namespace OpenSHC
