#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    /*
      Loads the map of a 1-based mission number (1-20), then sets up the lord for that mission. The map names are a
      list of char* that starts at MissionAestheticsDefinedData.field_0x3c.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6880
    void MapPropertiesState::loadMissionMapAndSetLord(int missionNumber)
    {
        missionNumber--;
        // the original tests each group of five missions on its own, with the same call in every branch
        if (missionNumber < 5) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
        } else if (missionNumber < 10) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
        } else if (missionNumber < 15) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
        } else if (missionNumber < 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                (char*)(&DAT_MissionAestheticsDefinedData::instance.field_0x3c)[missionNumber]);
        }
        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setMissionNumberSpecificLord, DAT_UnitsState::ptr)(
            missionNumber + 1);
    }

} // namespace Map
} // namespace OpenSHC
