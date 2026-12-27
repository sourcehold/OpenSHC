#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC280
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC110
    void MapPropertiesState::resetMilitaryCampaignMissionState()
    {
        DAT_GameState.mapAndTime.militaryCampaignStage = 0;
        DAT_GameState.mapAndTime.monthCopy = (short)DAT_GameState.mapAndTime.month;
        DAT_GameState.mapAndTime.militaryCampaignAttackTauntPlayed = 0;
        DAT_GameState.mapAndTime.militaryCampaignFlags = 0;
        DAT_GameState.mapAndTime.yearCopy = (short)DAT_GameState.mapAndTime.year;
        if (DAT_GameCore.missionNumber1to20 == 17) {
            DAT_GameState.mapAndTime.yearCopy = (short)DAT_GameState.mapAndTime.year;
            DAT_GameState.mapAndTime.monthCopy = (short)(DAT_GameState.mapAndTime.month + 1);
        } else if (DAT_GameCore.missionNumber1to20 == 18) {
            DAT_GameState.mapAndTime.yearCopy = (short)DAT_GameState.mapAndTime.year;
            DAT_GameState.mapAndTime.monthCopy = (short)(DAT_GameState.mapAndTime.month + 1);
            return;
        } else if (DAT_GameCore.missionNumber1to20 == 19) {
            DAT_GameState.mapAndTime.yearCopy = (short)DAT_GameState.mapAndTime.year;
            DAT_GameState.mapAndTime.monthCopy = (short)(DAT_GameState.mapAndTime.month + 6);
        } else if (DAT_GameCore.missionNumber1to20 == 20) {
            DAT_GameState.mapAndTime.yearCopy = (short)DAT_GameState.mapAndTime.year;
            DAT_GameState.mapAndTime.monthCopy = (short)(DAT_GameState.mapAndTime.month + 3);
        } else {
            return;
        }
        if (DAT_GameState.mapAndTime.month >= 12) {
            DAT_GameState.mapAndTime.month -= 12;
            DAT_GameState.mapAndTime.year++;
        }
    }

}
}
