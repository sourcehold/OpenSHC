#include "../GameCore.func.hpp"

#include "OpenSHC/Game/GameCoreConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046BF70
    // FUNCTION: STRONGHOLDCRUSADER 0x0046BD50
    void GameCore::recomputeTrailMissionStartDates(int trailNumber)
    {
        // trailNumber 0 resets all trails, otherwise 1 = skirmish, 2 = warchest, 3 = extreme
        if (trailNumber == 0 || trailNumber == 1) {
            this->skirmishTrailYearReached = TRSY_SKIRMISH_TRAIL * 12;
        }
        if (trailNumber == 0 || trailNumber == 2) {
            this->warchestTrailYearReached = TRSY_WARCHEST_TRAIL * 12;
        }
        if (trailNumber == 0 || trailNumber == 3) {
            this->extremeTrailYearReached = TRSY_EXTREME_TRAIL * 12;
        }

        if (trailNumber == 0 || trailNumber == 1) {
            int mission;
            for (mission = 0; mission < 50; ++mission) {
                if (this->skirmishTrailMonthsTakenOrChicken[mission] == -TRCH_PENALTY_MONTHS) {
                    this->skirmishTrailStartDateInMonths[mission] = this->skirmishTrailYearReached;
                    this->skirmishTrailYearReached += TRCH_PENALTY_MONTHS;
                    continue;
                }
                if (this->skirmishTrailMonthsTakenOrChicken[mission] < 0) {
                    break;
                }
                this->skirmishTrailStartDateInMonths[mission] = this->skirmishTrailYearReached;
                this->skirmishTrailYearReached += this->skirmishTrailMonthsTakenOrChicken[mission];
            }
            if (mission != 50) {
                this->skirmishTrailStartDateInMonths[mission] = this->skirmishTrailYearReached;
            }
        }

        if (trailNumber == 0 || trailNumber == 2) {
            int mission;
            for (mission = 0; mission < 30; ++mission) {
                if (this->warchestTrailMonthsTakenOrChicken[mission] == -TRCH_PENALTY_MONTHS) {
                    this->warchestTrailStartDatesInMonths[mission] = this->warchestTrailYearReached;
                    this->warchestTrailYearReached += TRCH_PENALTY_MONTHS;
                    continue;
                }
                if (this->warchestTrailMonthsTakenOrChicken[mission] < 0) {
                    break;
                }
                this->warchestTrailStartDatesInMonths[mission] = this->warchestTrailYearReached;
                this->warchestTrailYearReached += this->warchestTrailMonthsTakenOrChicken[mission];
            }
            if (mission != 30) {
                this->warchestTrailStartDatesInMonths[mission] = this->warchestTrailYearReached;
            }
        }

        if (trailNumber == 0 || trailNumber == 3) {
            int mission;
            for (mission = 0; mission < 20; ++mission) {
                if (this->extremeTrailMonthsTakenOrChicken[mission] == -TRCH_PENALTY_MONTHS) {
                    this->extremeTrailStartDatesInMonths[mission] = this->extremeTrailYearReached;
                    this->extremeTrailYearReached += TRCH_PENALTY_MONTHS;
                    continue;
                }
                if (this->extremeTrailMonthsTakenOrChicken[mission] < 0) {
                    break;
                }
                this->extremeTrailStartDatesInMonths[mission] = this->extremeTrailYearReached;
                this->extremeTrailYearReached += this->extremeTrailMonthsTakenOrChicken[mission];
            }
            if (mission != 20) {
                this->extremeTrailStartDatesInMonths[mission] = this->extremeTrailYearReached;
            }
        }
    }

}
}
