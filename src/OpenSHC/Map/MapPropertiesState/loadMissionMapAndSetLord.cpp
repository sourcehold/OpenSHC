#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    /*
      Loads the map of a 1-based mission number (1-20), then sets up the lord for that mission. The map names are four
      chapters of five missions, which is why the original has four identical branches.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6880
    void MapPropertiesState::loadMissionMapAndSetLord(int missionNumber)
    {
        missionNumber--;
        if (missionNumber < 5) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[0][missionNumber]);
        } else if (missionNumber < 10) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[1][missionNumber - 5]);
        } else if (missionNumber < 15) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[2][missionNumber - 10]);
        } else if (missionNumber < 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMap, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[3][missionNumber - 15]);
        }
        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setMissionNumberSpecificLord, DAT_UnitsState::ptr)(
            missionNumber + 1);
    }

} // namespace Map
} // namespace OpenSHC
