// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../CrusadeMissionIntro.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/INT_00eb9ae8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D8DB0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8A20
        void CrusadeMissionIntro::ReadMapHeaderFromFile(TCHAR* mapName)
        {
            // The original copies the name and appends the extension inline, so the macro is used here.
            TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
            _tcscpy(fileName, mapName);
            // ".map"
            _tcscat(fileName, TEXT(S__MAP_005A2294));
            DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, fileName);
            FilePackagerObj.readMapHeader(TRUE);
            INT_00eb9ae8 = 1;
        }

    }
}
}
