#include "../../Game.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2DataArray.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data_Count.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ed2bdc.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0e48.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed27f0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2be0.hpp"

namespace OpenSHC {
namespace Game {

    using DE::SHCDE::eTextSections;

    // FUNCTION: STRONGHOLDCRUSADER 0x004D9400
    void Skirmish::Skirmish_PrepareLeaderboardView()
    {
        for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
            INT_ARRAY_00eb0e48::instance[i] = 1;
        }
        // filter 1 hides the custom maps (no trail mission score), filter 2 the trail missions
        if (DAT_00ed3124::instance == 1) {
            for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                if (!DAT_SkMasters2DataArray::instance[i].score) {
                    INT_ARRAY_00eb0e48::instance[i] = 0;
                }
            }
        } else if (DAT_00ed3124::instance == 2) {
            for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                if (DAT_SkMasters2DataArray::instance[i].score) {
                    INT_ARRAY_00eb0e48::instance[i] = 0;
                }
            }
        }
        // columns 0 and 1 keep the stored order, forwards or backwards
        if (DAT_MissionDefinedData::instance.sortColumn <= 1) {
            INT_00eb9b60::instance = 0;
            if (DAT_MissionDefinedData::instance.descending == 1) {
                for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                    if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                        INT_ARRAY_00eb96d8::instance[INT_00eb9b60::instance] = i;
                        INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                    }
                }
            } else if (!DAT_MissionDefinedData::instance.descending) {
                for (int left = DAT_SkMasters2Data_Count::instance, i = DAT_SkMasters2Data_Count::instance - 1; i >= 0;
                    left--, i--) {
                    if (INT_ARRAY_00eb0e48::instance[left - 1] != 0) {
                        INT_ARRAY_00eb96d8::instance[INT_00eb9b60::instance] = i;
                        INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                    }
                }
            }
            return;
        }
        // date
        if (DAT_MissionDefinedData::instance.sortColumn == 4) {
            INT_00eb9b60::instance = 0;
            for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                    INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                    INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                        = ((DAT_SkMasters2DataArray::instance[i].localTimeYear - 2000) * 16
                              + DAT_SkMasters2DataArray::instance[i].localTimeMonth)
                            * 32
                        + DAT_SkMasters2DataArray::instance[i].localTimeDay;
                    INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                }
            }
            MACRO_CALL(Game::Skirmish_Func::Skirmish_SortAIOpponentOrder)(DAT_MissionDefinedData::instance.descending);
            return;
        }
        // mission: trail missions by score, custom maps by the first two letters of their name
        if (DAT_MissionDefinedData::instance.sortColumn == 2) {
            INT_00eb9b60::instance = 0;
            if (DAT_00ed3124::instance == 1) {
                for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                    if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                        INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                        INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                            = 0x50 - DAT_SkMasters2DataArray::instance[i].score;
                        INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                    }
                }
            } else {
                for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                    if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                        if (DAT_SkMasters2DataArray::instance[i].score) {
                            strcpy(DAT_SkMasters2DataArray::instance[i].mapName,
                                MACRO_CALL_MEMBER(
                                    Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                                    DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_SkMasters2DataArray::instance[i].score));
                        }
                        byte first = DAT_SkMasters2DataArray::instance[i].mapName[0];
                        if (first >= 'A' && first <= 'Z') {
                            first = first + 0x20;
                        }
                        byte second = DAT_SkMasters2DataArray::instance[i].mapName[1];
                        if (second >= 'A' && second <= 'Z') {
                            second = second + 0x20;
                        }
                        INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance] = -1 - first * 0x100 - second;
                        INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                        INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                    }
                }
            }
            MACRO_CALL(Game::Skirmish_Func::Skirmish_SortAIOpponentOrder)(DAT_MissionDefinedData::instance.descending);
            return;
        }
        // duration
        if (DAT_MissionDefinedData::instance.sortColumn == 3) {
            INT_00eb9b60::instance = 0;
            for (int i = 0; i < DAT_SkMasters2Data_Count::instance; i++) {
                if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                    INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                    INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                        = -1 - DAT_SkMasters2DataArray::instance[i].gameDurationInMinutes;
                    INT_00eb9b60::instance = INT_00eb9b60::instance + 1;
                }
            }
            MACRO_CALL(Game::Skirmish_Func::Skirmish_SortAIOpponentOrder)(DAT_MissionDefinedData::instance.descending);
        }
    }
}
}
