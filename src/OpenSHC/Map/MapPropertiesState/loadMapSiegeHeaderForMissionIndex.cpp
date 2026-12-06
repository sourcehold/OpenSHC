#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    /*
      Loads the siege header sections of the map for a 1-based mission number (1-20). The map names are a list of
      char* that starts at MissionAestheticsDefinedData.field_0x3c. Does nothing when the number is out of range.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6820
    void MapPropertiesState::loadMapSiegeHeaderForMissionIndex(int missionNumber)
    {
        missionNumber--;
        if (missionNumber < 5) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
            return;
        }
        if (missionNumber < 10) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
            return;
        }
        if (missionNumber < 15) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
            return;
        }
        if (missionNumber < 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
        }
    }

} // namespace Map
} // namespace OpenSHC
