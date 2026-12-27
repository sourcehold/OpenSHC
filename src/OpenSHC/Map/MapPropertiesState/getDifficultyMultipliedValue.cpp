#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7C20
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7AB0
    int MapPropertiesState::getDifficultyMultipliedValue(int value)
    {
        if (DAT_GameCore.gameMode_2 == 0 && DAT_GameCore.missionNumber1to20 == 8) {
            return value;
        }
        return DAT_MissionAestheticsDefinedData.DifficultyEventMultipliers[DAT_GameState.mapAndTime.difficulty] * value
            / 100;
    }

}
}
