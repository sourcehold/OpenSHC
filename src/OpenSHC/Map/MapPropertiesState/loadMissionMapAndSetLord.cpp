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
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C69F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004C6880
    void MapPropertiesState::loadMissionMapAndSetLord(int missionNumber)
    {
        missionNumber--;
        if (missionNumber < 5) {
            this->loadMap(DAT_MissionAestheticsDefinedData.missionMapNames[0][missionNumber]);
        } else if (missionNumber < 10) {
            this->loadMap(DAT_MissionAestheticsDefinedData.missionMapNames[1][missionNumber - 5]);
        } else if (missionNumber < 15) {
            this->loadMap(DAT_MissionAestheticsDefinedData.missionMapNames[2][missionNumber - 10]);
        } else if (missionNumber < 20) {
            this->loadMap(DAT_MissionAestheticsDefinedData.missionMapNames[3][missionNumber - 15]);
        }
        DAT_UnitsState.setMissionNumberSpecificLord(missionNumber + 1);
    }

} // namespace Map
} // namespace OpenSHC
