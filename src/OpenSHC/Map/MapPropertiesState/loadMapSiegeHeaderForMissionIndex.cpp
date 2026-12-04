#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    /*
      Loads the siege header sections of the map for a 1-based mission number (1-20). The map names are a list of
      char* that starts at MissionAestheticsDefinedData.field_0x3c. Does nothing when the number is out of range.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6820
    void MapPropertiesState::loadMapSiegeHeaderForMissionIndex(char* missionNumber)
    {
        // fixme: the header declares the mission number as char*, it is an int
        missionNumber--;
        // the original tests each group of five missions on its own, with the same call in every branch
        if ((int)missionNumber < 5) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[(int)missionNumber]);
            return;
        }
        if ((int)missionNumber < 10) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[(int)missionNumber]);
            return;
        }
        if ((int)missionNumber < 15) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[(int)missionNumber]);
            return;
        }
        if ((int)missionNumber < 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[(int)missionNumber]);
        }
    }

} // namespace Map
} // namespace OpenSHC
