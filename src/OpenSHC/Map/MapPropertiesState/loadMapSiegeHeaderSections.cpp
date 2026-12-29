#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C3280
    // FUNCTION: STRONGHOLDCRUSADER 0x004C3110
    void MapPropertiesState::loadMapSiegeHeaderSections(TCHAR* mapName)
    {
        DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, mapName);
        FilePackagerObj.readMapHeaderSectionByID(DAT_MapDefinedData.MapSectionAddressArray, 1063);
        FilePackagerObj.readMapHeaderSectionByID(DAT_MapDefinedData.MapSectionAddressArray, 1062);
        FilePackagerObj.readMapHeaderSectionByID(DAT_MapDefinedData.MapSectionAddressArray, 1064);
        FilePackagerObj.readMapHeaderSectionByID(DAT_MapDefinedData.MapSectionAddressArray, 1056);
        FilePackagerObj.readMapHeaderSectionByID(DAT_MapDefinedData.MapSectionAddressArray, 1057);
        if (FilePackagerObj.loadedFileVersion < 154) {
            DAT_MapPropertiesState.removeProcessedInvasionEvents();
        }
    }

}
}
