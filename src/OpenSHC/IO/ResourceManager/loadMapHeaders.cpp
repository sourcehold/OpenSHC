// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../ResourceManager.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_LoadingBarProgress.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00478CB0
    // FUNCTION: STRONGHOLDCRUSADER 0x00478AE0
    void ResourceManager::loadMapHeaders(BOOLEnum drawLoadingBar)
    {
#ifdef OPENSHC_EXTREME
        this->discoverMapFiles(TEXT(S_MAPSEXTREME_MAP_005A649C));
#else
#ifdef UNICODE
        this->discoverMapFiles(TEXT(S_MAPS_MAP_005A64B0));
#else
        this->discoverMapFiles(s_maps_map_005a64b0);
#endif
#endif
        this->loadedMapsCount = this->mapFileCounter;

        for (int mapIndex = 0; mapIndex < this->mapFileCounter; ++mapIndex) {
            TCHAR* mapName = this->mapNames_getLoadedMapNameForIndex(mapIndex);
            _tcscpy(this->mapNames[mapIndex], mapName);

            TCHAR resourceFileName[OPENSHC_FILE_NAME_BUFFER_LENGTH];
            _tcscpy(resourceFileName, mapName);
#ifdef UNICODE
            _tcscat(resourceFileName, TEXT(S__MAP_005A2294));
#else
            strcat(resourceFileName, s__map_005a2294);
#endif
            DAT_ResourceManager.resolveResourceFileName(FRT_MAPS, resourceFileName);
            FilePackagerObj.readMapHeader(FALSE);

            this->mapMetaInfoArray[mapIndex].loadedMapsChecksumArray = DAT_ResourceManager.fileHashFunctionByteByByte();
            this->mapMetaInfoArray[mapIndex].mapType = DAT_GameCore.mapType;
            this->mapMetaInfoArray[mapIndex].mapLocked = DAT_GameCore.savedMapLocked;
            this->mapMetaInfoArray[mapIndex].mapBalance = DAT_GameCore.savedMapBalance;
            this->mapMetaInfoArray[mapIndex].mapEndInt2 = DAT_GameCore.savedMapEndInt2;
            this->mapMetaInfoArray[mapIndex].mapPlayerCount = DAT_GameCore.mapPlayerCount;
            this->mapMetaInfoArray[mapIndex].int0 = DAT_MapPropertiesState.scenarionMissionType;
            this->mapMetaInfoArray[mapIndex].mapType2 = DAT_MapPropertiesState.scenarioMissionSiegeOrInvasion;

            int _progress = mapIndex * 100;
            if (drawLoadingBar == TRUE) {
                DAT_TextureRenderCoreObject.drawLoadingProgressBar(
                    (Graphics::GmID)((_progress / this->mapFileCounter) + 80 + DAT_LoadingBarProgress),
                    DAT_LoadingBarProgress + 180);
            }
        }
    }

} // namespace IO
} // namespace OpenSHC
