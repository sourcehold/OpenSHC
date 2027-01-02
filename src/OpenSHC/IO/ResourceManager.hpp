/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/IO/ResourceManager.hpp'
*/

#pragma once

#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/IO/FileResourceTypeInt.hpp"
#include "OpenSHC/IO/Helpers/OPENFILENAMEA_Truncated.hpp"
#include "OpenSHC/Map/MapMetaInfo.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "crtdefs.h"
#include "winnt.h"

namespace OpenSHC {
namespace IO {

    using OpenSHC::IO::FileResourceType;
    using OpenSHC::IO::FileResourceTypeInt;
    using OpenSHC::IO::Helpers::OPENFILENAMEA_Truncated;
    using OpenSHC::Map::MapMetaInfo;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x000FC794
    class ResourceManager {
    public:
        int mapFileCounter; // 0x00000000 length: 4
        int loadPositionInCurrentResource; // 0x00000004 length: 4
        char strFile[4]; // 0x00000008 length: 4
        dword currentSectionIndex; // 0x0000000C length: 4
        dword mbr_0x10; // 0x00000010 length: 4
        int mapHeaderMagicByte; // 0x00000014 length: 4
        byte unused_0x18[985]; // 0x00000018 length: 985
        char strFileTitle[1001]; // 0x000003F1 length: 1001
        bool isConfigPathLoaded; // 0x000007DA length: 1
        // the language versions (UNICODE) keep the paths and the map names wide. The paddings are the alignment the
        // compiler gives a wide array and the int behind it, written out as the class is packed
#ifdef UNICODE
        undefined1 padding_0x7db;
        TCHAR configPath[1001];
        undefined1 padding_0xfae[2];
#else
        char configPath[1001]; // 0x000007DB length: 1001
#endif
        FileResourceTypeInt currentActiveResourceType; // 0x00000BC4 length: 4
        TCHAR loadedMapNames[500][1001]; // 0x00000BC8 length: 500500
        undefined1 padding_0x7aedc[4]; // 0x0007AEDC length: 4
        TCHAR resourceFileNameArray[20][1001]; // 0x0007AEE0 length: 20020
        int mapFileTimes[500]; // 0x0007FD14 length: 2000
        byte unused_0x804e4[2006]; // 0x000804E4 length: 2006
        OPENFILENAMEA_Truncated openFileNameA; // 0x00080CBA length: 76
        undefined1 padding_0x80d06[2]; // 0x00080D06 length: 2
        int fileHandle; // 0x00080D08 length: 4
        MapMetaInfo mapMetaInfoArray[500]; // 0x00080D0C length: 6000
        TCHAR mapNames[500][1001]; // 0x0008247C length: 500500
        int loadedMapsCount; // 0x000FC790 length: 4

    private:
        ResourceManager(ResourceManager const&);
        void operator=(ResourceManager const&);

    public:
        ~ResourceManager();

        ResourceManager();

        void loadMapMetaByID(dword id);

        dword getChecksumOfMapByName(TCHAR* mapNameAddress);

        TCHAR* mapNames_getLoadedMapNameForIndex(int mapIndex);

        char* getFileNameOfCurrentActiveResource();
#ifdef UNICODE
        // the language versions' names are wide: getFileNameOfCurrentActiveResource gives a narrow copy
        TCHAR* getWideFileNameOfCurrentActiveResource();
#endif

        void loadConfigPathTxt();

        BOOLEnum doesFileExist(TCHAR* filename);

        void setGfxFileFilter();

        void setHelpFileFilter();

        void setSoundFileFilter();

        int getSimpleFirst1024ByteSumOfFile(char* filename);

        void mapNames_syncLoadedMapNames();

        void swapMapDataWithNextMap(int _mapFileIndex);

        void replaceMapNameWith(dword id1, dword id2);

        TCHAR* getCurrentResourceBaseName();

        BOOLEnum doesFileOfActiveResourceExist();

        void resetOpenFileNameStruct();

        BOOLEnum readCurrentResourceIntoDestination(void* destination, size_t size);

        int getCurrentResourceSize();

        BOOLEnum readFirstPartOfCurrentResourceIntoMemory(void* destination, int partSize, char* fileExtension);

        BOOLEnum readNextPartOfCurrentResourceIntoMemory(void* destination, int partSize, char* fileExtension);

        BOOLEnum showOpenGfxFileDialog();

        BOOLEnum showOpenHelpFileDialog(LPCSTR param_1);

        BOOLEnum showSaveHelpFileDialog();

        BOOLEnum showOpenSoundFileDialog();

        int fileHashFunctionByteByByte();

        TSTRING paths_getDocumentsFolderString(bool param_2);

        TSTRING paths_getSavesPath(bool param_2);

        TSTRING paths_getDocumentsMapsFolderString(bool prependUserPath);

        void discoverMapFiles(TCHAR const* param_1);

        void resolveResourceFileName(FileResourceType resourceType, TCHAR const* shortFileName);
#ifdef UNICODE
        void resolveResourceFileName(FileResourceType resourceType, char const* shortFileName);
#endif

        void loadMapHeaders(BOOLEnum drawLoadingBar);

        void mapNames_filterMapsIfMapLock();
    };

#ifdef UNICODE
    static_assert_cpp98_obj(sizeof(ResourceManager) == 2056156, ResourceManager);
#else
    static_assert_cpp98_obj(sizeof(ResourceManager) == 1034132, ResourceManager);
#endif

#pragma pack(pop)

} // namespace IO
} // namespace OpenSHC
