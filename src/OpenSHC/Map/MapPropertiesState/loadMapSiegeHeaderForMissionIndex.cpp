#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    /*
      Loads the siege header sections of the map for a 1-based mission number (1-20). The map names are four chapters of
      five missions, which is why the original has four identical branches. Does nothing when the number is out of
      range.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6820
    void MapPropertiesState::loadMapSiegeHeaderForMissionIndex(int missionNumber)
    {
        missionNumber--;
        if (missionNumber < 5) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[0][missionNumber]);
            return;
        }
        if (missionNumber < 10) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[1][missionNumber - 5]);
            return;
        }
        if (missionNumber < 15) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[2][missionNumber - 10]);
            return;
        }
        if (missionNumber < 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderSections, this)(
                DAT_MissionAestheticsDefinedData::instance.missionMapNames[3][missionNumber - 15]);
        }
    }

} // namespace Map
} // namespace OpenSHC
