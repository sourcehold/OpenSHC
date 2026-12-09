#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004BC110
    void MapPropertiesState::adjustEventMonthAndYearForSection1047()
    {
        DAT_GameState::instance.mapAndTime.militaryCampaignStage = 0;
        DAT_GameState::instance.mapAndTime.monthCopy = (short)DAT_GameState::instance.mapAndTime.month;
        DAT_GameState::instance.mapAndTime.field3183_0x27dc = 0;
        DAT_GameState::instance.mapAndTime.militaryCampaignFlags = 0;
        DAT_GameState::instance.mapAndTime.yearCopy = (short)DAT_GameState::instance.mapAndTime.year;
        // the last four campaign missions (17-20) move the event a few months on
        if (DAT_GameCore::instance.missionNumber1to20 == 17) {
            DAT_GameState::instance.mapAndTime.yearCopy = (short)DAT_GameState::instance.mapAndTime.year;
            DAT_GameState::instance.mapAndTime.monthCopy = (short)(DAT_GameState::instance.mapAndTime.month + 1);
        } else if (DAT_GameCore::instance.missionNumber1to20 == 18) {
            DAT_GameState::instance.mapAndTime.yearCopy = (short)DAT_GameState::instance.mapAndTime.year;
            DAT_GameState::instance.mapAndTime.monthCopy = (short)(DAT_GameState::instance.mapAndTime.month + 1);
            return;
        } else if (DAT_GameCore::instance.missionNumber1to20 == 19) {
            DAT_GameState::instance.mapAndTime.yearCopy = (short)DAT_GameState::instance.mapAndTime.year;
            DAT_GameState::instance.mapAndTime.monthCopy = (short)(DAT_GameState::instance.mapAndTime.month + 6);
        } else if (DAT_GameCore::instance.missionNumber1to20 == 20) {
            DAT_GameState::instance.mapAndTime.yearCopy = (short)DAT_GameState::instance.mapAndTime.year;
            DAT_GameState::instance.mapAndTime.monthCopy = (short)(DAT_GameState::instance.mapAndTime.month + 3);
        } else {
            return;
        }
        // fixme: the original wraps month/year here, not the monthCopy/yearCopy it just advanced, so monthCopy can
        // end up at 12 or more
        if (DAT_GameState::instance.mapAndTime.month >= 12) {
            DAT_GameState::instance.mapAndTime.month -= 12;
            DAT_GameState::instance.mapAndTime.year++;
        }
    }

}
}
