// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../RankingGames.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Skirmish/Enums/LeaderBoardFilter.hpp"
#include "OpenSHC/Game/Skirmish/Enums/LeaderBoardSortColumn.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ed2bdc.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0e48.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed27f0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2be0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004D9400
        void RankingGames::Skirmish_PrepareLeaderboardView()
        {
            for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                INT_ARRAY_00eb0e48::instance[i] = 1;
            }
            // custom maps have no trail mission score
            if (DAT_00ed3124::instance == OpenSHC::Game::Skirmish::Enums::LBF_CRUSADER_TRAIL_ONLY) {
                for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                    if (!DAT_SkMasters2Data::instance.entries[i].score) {
                        INT_ARRAY_00eb0e48::instance[i] = 0;
                    }
                }
            } else if (DAT_00ed3124::instance == OpenSHC::Game::Skirmish::Enums::LBF_CUSTOM_GAMES_ONLY) {
                for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                    if (DAT_SkMasters2Data::instance.entries[i].score) {
                        INT_ARRAY_00eb0e48::instance[i] = 0;
                    }
                }
            }
            // columns 0 and 1 keep the stored order, forwards or backwards
            if (DAT_MissionDefinedData::instance.sortColumn <= OpenSHC::Game::Skirmish::Enums::LBSC_UNKNOWN_1) {
                INT_00eb9b60::instance = 0;
                if (DAT_MissionDefinedData::instance.descending == TRUE) {
                    for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                        if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                            INT_ARRAY_00eb96d8::instance[INT_00eb9b60::instance] = i;
                            INT_00eb9b60::instance++;
                        }
                    }
                } else if (!DAT_MissionDefinedData::instance.descending) {
                    for (int k = 0; k < DAT_SkMasters2Data::instance.count; k++) {
                        int const i = DAT_SkMasters2Data::instance.count - 1 - k;
                        if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                            INT_ARRAY_00eb96d8::instance[INT_00eb9b60::instance] = i;
                            INT_00eb9b60::instance++;
                        }
                    }
                }
                return;
            }
            if (DAT_MissionDefinedData::instance.sortColumn == OpenSHC::Game::Skirmish::Enums::LBSC_DATE) {
                INT_00eb9b60::instance = 0;
                for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                    if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                        INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                        // packed as year since 2000, month (4 bits), day (5 bits)
                        INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                            = ((DAT_SkMasters2Data::instance.entries[i].localTimeYear - 2000) * 16
                                  + DAT_SkMasters2Data::instance.entries[i].localTimeMonth)
                                * 32
                            + DAT_SkMasters2Data::instance.entries[i].localTimeDay;
                        INT_00eb9b60::instance++;
                    }
                }
                MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::Skirmish_SortAIOpponentOrder)(
                    DAT_MissionDefinedData::instance.descending);
                return;
            }
            // trail missions by score, custom maps by the first two letters of their name
            if (DAT_MissionDefinedData::instance.sortColumn == OpenSHC::Game::Skirmish::Enums::LBSC_MISSION) {
                INT_00eb9b60::instance = 0;
                if (DAT_00ed3124::instance == OpenSHC::Game::Skirmish::Enums::LBF_CRUSADER_TRAIL_ONLY) {
                    for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                        if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                            INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                            INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                                = 80 - DAT_SkMasters2Data::instance.entries[i].score; // earlier missions first
                            INT_00eb9b60::instance++;
                        }
                    }
                } else {
                    for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                        // a reference to the entry, as indexing entries[i] each time loads the fields through another
                        // base
                        OpenSHC::IO::SkMasterDataEntry& entry = DAT_SkMasters2Data::instance.entries[i];
                        if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                            if (entry.score) {
                                strcpy(entry.mapName,
                                    MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_TRAIL_NAMES_CRU, entry.score));
                            }
                            byte first = entry.mapName[0];
                            if (first >= 'A' && first <= 'Z') {
                                first += 'a' - 'A';
                            }
                            byte second = entry.mapName[1];
                            if (second >= 'A' && second <= 'Z') {
                                second += 'a' - 'A';
                            }
                            // sort key: the first two letters, lower-cased, as one number, so the names sort
                            // alphabetically; negated like the keys of the other columns
                            INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance] = -1 - first * 256 - second;
                            INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                            INT_00eb9b60::instance++;
                        }
                    }
                }
                MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::Skirmish_SortAIOpponentOrder)(
                    DAT_MissionDefinedData::instance.descending);
                return;
            }
            if (DAT_MissionDefinedData::instance.sortColumn == OpenSHC::Game::Skirmish::Enums::LBSC_DURATION) {
                INT_00eb9b60::instance = 0;
                for (int i = 0; i < DAT_SkMasters2Data::instance.count; i++) {
                    if (INT_ARRAY_00eb0e48::instance[i] != 0) {
                        INT_ARRAY_00ed27f0::instance[INT_00eb9b60::instance] = i;
                        INT_ARRAY_00ed2be0::instance[INT_00eb9b60::instance]
                            = -1 - DAT_SkMasters2Data::instance.entries[i].gameDurationInMinutes;
                        INT_00eb9b60::instance++;
                    }
                }
                MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::Skirmish_SortAIOpponentOrder)(
                    DAT_MissionDefinedData::instance.descending);
            }
        }

    }
}
}
